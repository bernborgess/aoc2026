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

  # Workaround for Nix 2.24.10+ stale temporary directory variables.
  # Nix Environment Selector may retain TMPDIR/TEMP paths after the
  # nix-shell session that created them has ended, breaking compiler
  # wrappers and language servers (e.g. Clang).
  shellHook = ''
    unset TEMP
    unset TMP
    unset TEMPDIR
    unset TMPDIR
  '';
}
