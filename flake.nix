{
  description = "CUI Framework Demo";

  inputs = {
    nixpkgs.url = "flake:nixpkgs";
    cui = {
      url = "github:yappologistic/CUI/v1.5.0";
      flake = false;
    };
  };

  outputs =
    {
      self,
      nixpkgs,
      cui,
    }:
    let
      systems = [ "x86_64-linux" ];
      eachSystem = f: nixpkgs.lib.genAttrs systems (system: f system nixpkgs.legacyPackages.${system});

      # 开发与打包共用同一套依赖，保证 nix develop 里手动 cmake 与 nix build 看到相同的头文件/库
      buildDeps =
        pkgs: with pkgs; [
          libx11
          xorgproto
          libGL
        ];

      nativeDeps =
        pkgs: with pkgs; [
          cmake
          pkg-config
        ];
    in
    {
      packages = eachSystem (system: pkgs: {
        default = pkgs.stdenv.mkDerivation {
          pname = "cuidemo";
          version = "0.1.0";
          src = ./.;

          nativeBuildInputs = nativeDeps pkgs;
          buildInputs = buildDeps pkgs;

          cmakeFlags = [
            "-DFETCHCONTENT_SOURCE_DIR_CUI=${cui}"
            # nixpkgs 的 cmake 钩子会传入绝对的 CMAKE_INSTALL_LIBDIR/INCLUDEDIR/BINDIR，
            # CUI 的 cui.pc 把它们拼在 ${prefix} 后面，得到 "${prefix}//nix/store/..."，
            # fixupPhase 的 pkg-config 校验会因此报 "Broken paths found in a .pc file"。
            # 用相对路径覆盖（钩子参数在前，用户参数在后，后者生效）。
            "-DCMAKE_INSTALL_LIBDIR=lib"
            "-DCMAKE_INSTALL_INCLUDEDIR=include"
            "-DCMAKE_INSTALL_BINDIR=bin"
            # 沙箱里没有 DISPLAY，构建期运行 GUI demo 会直接失败；
            # 运行交给 nix run（在用户环境里执行 $out/bin/cuidemo）
            "-DCUIDEMO_RUN_AFTER_BUILD=OFF"
          ];

          meta = {
            description = "CUI framework demo";
            mainProgram = "cuidemo";
            platforms = [ "x86_64-linux" ];
          };
        };
      });

      apps = eachSystem (system: pkgs: {
        default = {
          type = "app";
          program = "${self.packages.${system}.default}/bin/cuidemo";
        };
      });

      devShells = eachSystem (system: pkgs: {
        default = pkgs.mkShell {
          packages = nativeDeps pkgs ++ buildDeps pkgs;
          shellHook = ''
            echo "CUIDemo dev shell — cmake -B build && cmake --build build"
          '';
        };
      });
    };
}
