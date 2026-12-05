{
  description = "OSE Course develop environment";

  inputs = {
    nixpkgs.url = "github:nixos/nixpkgs/nixos-unstable";
  };

  outputs = { self , nixpkgs ,... }: let
    system = "x86_64-linux";
    pkgs = import nixpkgs { inherit system; };
    dependencies = with pkgs; [
        gnumake
        nasm
        qemu
        gcc_multi
        binutils
        gdb
        php
    ];
  in {
    apps.${system}.default = {
      type = "app";
      program = "${pkgs.writeShellApplication {
        name = "os";
        runtimeInputs = dependencies;
        text = ''
          make run
        '';
      }}/bin/os";
    };
    devShells.${system}.default = pkgs.mkShell {
      packages = dependencies;
    };


  };
}