{
  pkgs ? import <nixpkgs> { },
}:

pkgs.mkShell {
  packages = with pkgs; [
    ghc
    cabal-install
    haskell-language-server
    fourmolu
    hlint
    clang
  ];

  shellHook = ''
    mkdir -p "$TMPDIR"
  '';
}
