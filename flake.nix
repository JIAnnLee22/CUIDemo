{
  description = "CUI Framework Demo";

  inputs = {
	  nixpkgs.url = "flake:nixpkgs";
		cui = {
		  url = "github:yappologistic/CUI/v1.5.0";
			flake = false;
		};
	};

	outputs = { nixpkgs,cui, ... }:
	  let
		  system = "x86_64-linux";
			pkgs = nixpkgs.legacyPackages.${system};
    in {
		  packages.${system}.default = pkgs.stdenv.mkDerivation {
			  name = "cuidemo";
				src = ./.;

				nativeBuildInputs = with pkgs; [
				  cmake
					pkg-config
				];

				bulidInputs = with pkgs; [
				  libx11
					xorgproto
					libGL
				];

				NIX_CFLAGS_COMPILE = toString [
				  "-I${pkgs.lib.getDev pkgs.xorgproto}/include"
				];

				cmakeFlags = [
				  "-DFETCHCONTENT_SOURCE_DIR_CUI=${cui}"
					"-DX11_X11_INCLUDE_PATH=${pkgs.lib.getDev pkgs.libx11}/include"
					"-DX11_X11_LIB=${pkgs.lib.getLib pkgs.libx11}/lib/libX11.so"
				];
    };
  };
}
