# Pory development tools

Patina pins Porytiles v2.0.0 (modern and legacy) and Poryscript 3.6.1 using upstream release archives and SHA-256 checksums in versions.json. On Linux x86-64 or Windows WSL2 x86-64, run from the repository root:

```sh
python3 tools/pory/install.py
engine/tools/porytiles/porytiles --help
engine/tools/poryscript/poryscript -v
```

Binaries are local, ignored Git files. Upstream Poryscript JSON configuration and its license are tracked. The independent Verify Pory development tools workflow installs and smoke-tests them without a ROM build.

## Poryscript
New .pory files under engine/data compile into neighboring .inc files before normal dependency scanning, using the tracked font and command configuration. Existing .inc scripts are unchanged. Do not create a .pory file alongside a hand-authored .inc unless deliberately migrating it; the generated file supersedes it. CI installs Poryscript only when .pory files exist. Local users install it before building any .pory source. Direct conversion:

```sh
cd engine
tools/poryscript/poryscript -i data/maps/Example/scripts.pory -o data/maps/Example/scripts.inc -fc tools/poryscript/font_config.json -cc tools/poryscript/command_config.json
```

## Porytiles
Use the modern compiler for new tilesets; legacy is available for older recipes. See https://grunt-lucas.github.io/porytiles-user-docs/ for project setup and commands. Installation alone does not create tilesets, metatile registrations or Porymap map layouts. Preview and validate a compatible primary/secondary pair before integrating. Keep source artwork and generated derivatives subject to applicable licenses; public Git and CI artifacts are distribution too. Restricted inputs and outputs must remain local unless permission permits redistribution.

Upstream: https://github.com/grunt-lucas/porytiles and https://github.com/huderlem/poryscript. These tools retain their upstream licensing.
