<!-- agents-md-meta
module: tdelibs
tree: main/core/tdelibs/AGENTS.md
dependencies: arts, avahi-tqt, dbus-1-tqt, libart-lgpl, libr, tde-cmake, tqt
consumers: 150
-->

# AGENTS.md — tdelibs

## Purpose

`tdelibs` is the mandatory core library package of the Trinity Desktop
Environment. It supplies the shared libraries used by the desktop shell and by
applications: `tdecore`, `tdeui`, `tdeio`, DCOP, KParts, `tdehtml`, printing,
address-book, wallet, style, image and I/O-slave facilities, together with
translations and documentation. The authoritative module graph records 150
direct consumers, including the other core modules and a large part of the
application tree. Public headers, DCOP interfaces, exported symbols and library
SONAMEs are therefore a desktop-wide contract.

## Role in the TDE source tree

This repository is `main/core/tdelibs`, with this guide at
`main/core/tdelibs/AGENTS.md`. Its parent folder guide is
[main/core/AGENTS.md](../AGENTS.md). The authoritative module graph is
[main/.metadata/tde_module_dependencies.json](../../.metadata/tde_module_dependencies.json).
The graph records the direct dependencies and the 150 consumers; do not duplicate
that graph here. Changes to this module must remain compatible with core peers
such as `tdebase`, `tdepim` and `tdemultimedia`, as well as with applications that
link the installed libraries and pkg-config metadata.

## Layout

- [CMakeLists.txt](CMakeLists.txt) is the build entrypoint. It reads
  `TDEVersion`, applies `TDEMacros` and `TDESetupPaths`, calls
  `tde_setup_compiler_flags()`, enables testing, finds TQt, and defines the
  `WITH_*` feature options and `tde_add_library()` targets.
- The top-level CMakeLists.txt adds many library subdirectories directly; generated configuration such as config.h comes from config.h.cmake.
- [config.h.cmake](config.h.cmake) is the template for the generated `config.h`;
  [tdelibs.pc.cmake](tdelibs.pc.cmake) is the template for generated pkg-config
  metadata. Both generated files are build products and must never be committed.
- CMakeL10n.txt and the TDE translation macros drive translations, while admin/ holds shared build helpers.
- [CMakeL10n.txt](CMakeL10n.txt) selects the POT source from the sibling
  `tde-i18n` tree; `translations/` and `tde.pot` hold translation material. The
  `admin/` submodule supplies shared build helpers such as the Doxygen script.
- tdeunittest/ provides the unit-test harness used across the core library.
- Major source groups include `tdecore/`, `tdeui/`, `tdeio/`, `tdeioslave/`,
  `dcop/`, `tdeparts/`, `tdehtml/`, `tdeprint/`, `tdeabc/`, `kate/`, `kjs/`,
  `tdewallet/`, `tdestyles/`, `kded/`, `kdoctools/` and `networkstatus/`.
  `interfaces/`, `pics/`, `mimetypes/`, `doc/` and `licenses/` hold interfaces,
  artwork, MIME data, documentation and license texts.
- COMPILING and INSTALL are the authoritative build documents for this module.
- [README](README) describes every subdirectory and the library split;
  [NAMING](NAMING) documents DSO naming. [KDE3PORTING.html](KDE3PORTING.html),
  `TODO` and the autotools remnants (`configure.in.in`, `configure.in.bot`,
  `configure.in.mid`, `Makefile.am.in`, `Makefile.cvs`) are historical and must
  not be read as the current CMake build recipe.
- Licensing is split across [COPYING](COPYING), [COPYING.LIB](COPYING.LIB),
  [COPYING.BSD](COPYING.BSD), [COPYING-DOCS](COPYING-DOCS) and the `licenses/`
  directory; preserve the notice that applies to each file.
- Deliberately absent: there is no in-tree packaging metadata, no CI
  configuration, no linter or formatter, and no `.gitignore`. Packaging is
  maintained in the separate `packaging` repository.

## Build and verify

This is a CMake project built with the TDE macro package. The root
[CMakeLists.txt](CMakeLists.txt) sets up install paths and compiler flags,
appends `TQT_CXX_FLAGS`, uses `-Wl,--no-undefined` for shared and module links,
and applies `WITH_*` options, `WITH_ALL_OPTIONS` and conditional subdirectory
switches such as `WITH_XRANDR`. Distribution-wide configure flags belong to
`debian/rules` in the separate `packaging` repository; do not transcribe an
ad-hoc command or copy historical absolute paths out of [INSTALL](INSTALL).

Libraries are declared with `tde_add_library()` as `SHARED`, `STATIC` or
`STATIC_PIC`, with explicit `VERSION` values in the subdirectory build files.
Treat those versions, the generated [tdelibs.pc.cmake](tdelibs.pc.cmake) metadata
and the public headers as an ABI surface; change them deliberately. This module
consumes TQt through CMake rather than qmake. The threaded TQt variant and the
renamed tools `tqmake`, `tqmoc` and `tquic` are owned by the TQt dependency;
do not introduce a separate TQt build path here.

Testing is CMake/CTest based. The `tdeunittest/` library and
`tdeunittestmodrunner` program provide the reusable harness;
`tde_add_check_executable()` also supplies `build-check` and `check` targets.
Registered tests include `dcop/dcop-tests`, `tdeio/kmimetypetest`, the
`tdeabc/vcardparser/` cases, the `tdecore/tdeconfig_compiler/` cases and
`tdewallet/backed/backendtest`. Verify changes with the `check` target and by
building consumers that use the modified headers or libraries.

## Conventions

- Use the TDE `tde`/`TDE` prefixes for public API and preserve the TQt `tq`/`TQ`
  prefixes inherited from the toolkit. Exported symbol names, DCOP interfaces
  and installed header paths are compatibility contracts for 150 consumers.
- Follow [NAMING](NAMING) for DSOs: `tdeio_<protocol>`, `kded_<module>`,
  `kcm_<module>`, `lib<app>part` and `<applet>_panelapplet` are distinct
  conventions, and a plain `x.la` name must not be mixed with `libx.la`.
- Keep `config.h.cmake`, pkg-config templates and `VERSION` values in sync with
  public API changes, but never commit generated `config.h`, generated `.pc`
  files, moc or ui output, object files or apidoc output.
- Keep the GPL version 2 or later header block in build files and preserve the
  mixed GPL, LGPL, BSD and documentation licenses recorded in the root license
  files and `licenses/`.
- Do not add packaging metadata, branch-specific notes or machine-local build
  instructions; use the authoritative documentation and dependency graph above.

## Dependencies

This module directly depends on the following TDE modules:

- [arts](../../dependencies/arts/AGENTS.md)
- [avahi-tqt](../../dependencies/avahi-tqt/AGENTS.md)
- [dbus-1-tqt](../../dependencies/dbus-1-tqt/AGENTS.md)
- [libart-lgpl](../../dependencies/libart-lgpl/AGENTS.md)
- [libr](../../dependencies/libr/AGENTS.md)
- [tde-cmake](../../dependencies/tde-cmake/AGENTS.md)
- [tqt](../../dependencies/tqt/AGENTS.md)

Read each dependency guide listed above before working in this repository. Then follow the dependency links inside those guides and continue recursively until the whole dependency chain has been reviewed.

Authoritative dependency graph: [main/.metadata/tde_module_dependencies.json](../../.metadata/tde_module_dependencies.json).
