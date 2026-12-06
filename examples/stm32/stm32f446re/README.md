# STM32F446RE Example

## Dependencies
Initialize the CMSIS and STM32F4 device submodules:

```sh
git submodule update --init --recursive
```

# Build
```
make
```

# Flash
You need to install stlink tool one time

```
sudo apt install stlink-tools

```
Then flash the firmware:


```
st-flash write build/firmware.bin 0x08000000
```