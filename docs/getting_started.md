# Getting started

Start with the upstream `hello_world` compile check below. Then build the
[point-to-point sample](../samples/lora_p2p/README.md) for TX and RX in
separate directories. Both roles default to 916 MHz with RF disabled.

## Reference environment

| Component | Baseline |
| --- | --- |
| Zephyr | `v4.4.2` from [west.yml](../west.yml) |
| Zephyr SDK / Arm GCC | 1.0.1 / 14.3.0 |
| Python / west / CMake | 3.12.3 / 1.5.0 / 4.4.2 |
| Board / SoC | `adafruit_feather_m0_lora` / `samd21g18a` |

The manifest pins Zephyr. The other versions describe the recorded build.
Use a dedicated workspace and Python environment. Keep vendor SDK workspaces
separate.

## New workspace only

The following Bash example assumes Linux with Git, Python 3.12 and venv,
CMake, Ninja, Devicetree compiler and the Zephyr SDK with the Arm toolchain
installed. See the [pinned setup guide](https://github.com/zephyrproject-rtos/zephyr/blob/v4.4.2/doc/develop/getting_started/index.rst)
for host prerequisites. Start in an empty parent directory.

```sh
mkdir own-mesh-ws
cd own-mesh-ws
git clone --branch dev https://github.com/moon-mati/own-mesh.git own-mesh
python3.12 -m venv .venv
source .venv/bin/activate
python -m pip install west==1.5.0
west init -l own-mesh
west update
west packages pip --install
```

The workspace root contains `.west/`, `.venv/`, `own-mesh/`, `zephyr/` and
the imported projects. Only `own-mesh/` is the Own Mesh repository.
If the SDK is outside the search path, set `ZEPHYR_SDK_INSTALL_DIR` to its
installation directory in the current shell.

## Existing workspace

From `own-mesh-ws/`, activate the environment with
`source .venv/bin/activate` in each new shell. Check that west resolves the
expected root, revision and board.

```sh
west topdir
west --version
west list zephyr -f '{name} {revision} {path}'
git -C zephyr describe --tags --always
west boards | grep -w adafruit_feather_m0_lora
```

If you changed the manifest, review local module changes before updating the
workspace with `west update`.

## Build the upstream sample

Run from the workspace root. Keep the build directory specific to this
sample and board.

```sh
west build -b adafruit_feather_m0_lora -d build/smoke_test zephyr/samples/hello_world
```

Check the exit status, `build/smoke_test/zephyr/zephyr.elf`, and the FLASH and
RAM rows in the linker output. An incremental build may skip linking.
Use a fresh build directory to capture a new report. Compare the configuration
and warnings with the [first build record](validation/0001-hello-world.md).

Flashing, console output and RF exchange require separate
[hardware checks](hardware.md).
