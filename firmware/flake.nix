{
  inputs.nixpkgs.url = "github:NixOS/nixpkgs/nixos-unstable";

  outputs = { nixpkgs, ... }:
    let pkgs = nixpkgs.legacyPackages.x86_64-linux;
    in {
      devShells.x86_64-linux.default = pkgs.mkShell {
        packages = with pkgs; [
            gcc-arm-embedded-14 
            dfu-util
            python3
        ];
        GNUARMEMB_TOOLCHAIN_PATH = "${pkgs.gcc-arm-embedded-14}";
      };
    };
}
