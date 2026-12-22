

# AI Disclaimer
AI was used heavily in making this decompilation.

# Pokemon Stadium 2 (US)
A WIP decomp of Pokemon Stadium 2 (US/JP/EU English). This was originally based off work from pret/pokestadiumgs; however the vast majority of work originates from our original efforts.

Current US decompilation progress, including a per-source-file breakdown, is
documented in [COVERAGE.md](COVERAGE.md).

It builds the following ROMs:

* pokestadiumgs-us.z64: `md5: 1561c75d11cedf356a8ddb1a4a5f9d5d`
* pokestadiumgs-jp.z64: `md5: a17aadcc962393d476edc321e59c504b`
* pokestadiumgs-eu.z64: `md5: b1271db50d6ef8f6b53cc640c3743e4f`

Note: To use this repository, you must already have a rom for the game.

# Prerequisites

Under Debian / Ubuntu (which we recommend using), you can install them with the following commands:

```bash
sudo apt update
sudo apt install make git build-essential binutils-mips-linux-gnu python3 python3-pip python3-venv
```

**Please also ensure that the Python version installed is >3.7.**

The build process has a few python packages required that are located in `requirements.txt`.

To install them simply run in a terminal:

```bash
python3 -m pip install -r requirements.txt
```

# To use
1. Place the US Pokemon Stadium 2 (US/JP/EU English) rom into the repository's "/baseroms/VERSION/" folder as "baserom.z64". `VERSION` can be `us`, `jp`, or `eu`
2. Set up tools and extract the rom: `VERSION=us make init`
3. Re-assemble the rom: `make`

Done by [Team Hippodrome](https://discord.gg/8EvuQxbxu8).

Part of the [R.A.I.D. (Retro AI Development)](https://discord.gg/eCvnsvrjnY) community.
