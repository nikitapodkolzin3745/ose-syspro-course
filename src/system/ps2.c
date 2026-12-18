#include "system/x86.h"
#include <stdbool.h>
#include <stddef.h>
#include "lib/types.h"
#include "lib/asm_utils.h"
#include "lib/kernel_panic.h"
#include "lib/vga.h"
#include "system/interrupts.h"
#include "system/pic.h"

#define PS2_DATA       0x60
#define PS2_STATUS     0x64
#define PS2_COMMAND    0x64

#define STATUS_OUTPUT_FULL  (1 << 0)
#define STATUS_INPUT_FULL   (1 << 1)

#define CONFIG_IRQ1         (1 << 0)
#define CONFIG_IRQ12        (1 << 1)
#define CONFIG_PORT1_CLOCK  (1 << 4)
#define CONFIG_PORT2_CLOCK  (1 << 5)
#define CONFIG_TRANSLATION  (1 << 6)

#define CONTROLLER_SELF_TEST_OK  0x55
#define PORT_TEST_OK             0x00

#define DEVICE_ACK       0xFA
#define DEVICE_RESEND    0xFE
#define DEVICE_BAT_OK    0xAA

#define SCAN_CODE_SET_2  0x02

#define TIMEOUT_SPINS 10000000

static u8 read_status(void) {
    return (u8) do_in(PS2_STATUS);
}

static bool wait_input_empty(void) {
    for (size_t i = 0; i < TIMEOUT_SPINS; i++) {
        if (!(read_status() & STATUS_INPUT_FULL))
            return true;
    }

    return false;
}

static bool wait_output_full(void) {
    for (size_t i = 0; i < TIMEOUT_SPINS; i++) {
        if (read_status() & STATUS_OUTPUT_FULL)
            return true;
    }

    return false;
}

static void flush_output_buffer(void) {
    for (size_t i = 0; i < TIMEOUT_SPINS; i++) {
        if (!(read_status() & STATUS_OUTPUT_FULL))
            return;

        (void) do_in(PS2_DATA);
    }

    kernel_panic("PS/2: output buffer won't empty");
}

static void send_controller_command(u8 command) {
    if (!wait_input_empty())
        kernel_panic("PS/2: controller input timeout");

    do_out(PS2_COMMAND, command);
}

static void write_data(u8 data) {
    if (!wait_input_empty())
        kernel_panic("PS/2: data write timeout");

    do_out(PS2_DATA, data);
}

static u8 read_data(void) {
    if (!wait_output_full())
        kernel_panic("PS/2: data read timeout");

    return (u8) do_in(PS2_DATA);
}

static u8 read_config(void) {
    send_controller_command(0x20);
    return read_data();
}

static void write_config(u8 config) {
    send_controller_command(0x60);
    write_data(config);
}

static void run_self_test(u8 saved_config) {
    send_controller_command(0xAA);

    if (read_data() != CONTROLLER_SELF_TEST_OK)
        kernel_panic("PS/2: controller self-test failed");

    // Some controllers reset their configuration during self-test.
    write_config(saved_config);
}

static void test_port1(void) {
    send_controller_command(0xAB);

    if (read_data() != PORT_TEST_OK)
        kernel_panic("PS/2: port 1 test failed");
}

static void reset_keyboard(void) {
    // Device reset command.
    write_data(0xFF);

    // The device sends ACK and BAT completion code.
    // Their order is not guaranteed by the specification.
    u8 first = read_data();
    u8 second = read_data();

    bool ack_received =
        first == DEVICE_ACK || second == DEVICE_ACK;

    bool bat_received =
        first == DEVICE_BAT_OK || second == DEVICE_BAT_OK;

    if (!ack_received || !bat_received)
        kernel_panic("PS/2: keyboard reset failed");
}

static void send_keyboard_command(u8 command) {
    for (size_t attempt = 0; attempt < 3; attempt++) {
        write_data(command);

        u8 response = read_data();

        if (response == DEVICE_ACK)
            return;

        if (response != DEVICE_RESEND)
            kernel_panic("PS/2: unexpected keyboard response");
    }

    kernel_panic("PS/2: keyboard command resend limit");
}

static void configure_keyboard(void) {
    // Stop keyboard scanning.
    send_keyboard_command(0xF5);

    // Select scan code set.
    send_keyboard_command(0xF0);
    send_keyboard_command(SCAN_CODE_SET_2);

    // Start keyboard scanning.
    send_keyboard_command(0xF4);
}

void keyboard_handler(context* ctx) {

    // Read one raw scan code byte.
    u8 scancode = (u8) do_in(PS2_DATA);

    printf("PS/2 scan: 0x%x\n", (u32) scancode);

    // PIC is configured with AEOI in our kernel.
    // Therefore, no explicit EOI is necessary here.
}

void init_ps2_keyboard(void) {
    // 1. Disable both ports.
    send_controller_command(0xAD);
    send_controller_command(0xA7);

    // 2. Discard stale data.
    flush_output_buffer();

    // 3. Configure the controller.
    u8 config = read_config();

    config &= ~(CONFIG_IRQ1
              | CONFIG_IRQ12
              | CONFIG_PORT1_CLOCK
              | CONFIG_TRANSLATION);

    config |= CONFIG_PORT2_CLOCK;

    write_config(config);

    // 4. Controller self-test.
    run_self_test(config);

    // 5. Test the first port.
    test_port1();

    // 6. Enable the keyboard port.
    send_controller_command(0xAE);

    flush_output_buffer();

    // 7. Reset the keyboard.
    reset_keyboard();

    // 8. Configure keyboard scan code set.
    configure_keyboard();

    // 9. Enable IRQ1, keep IRQ12 disabled.
    config |= CONFIG_IRQ1;
    config &= ~CONFIG_IRQ12;

    write_config(config);

}

