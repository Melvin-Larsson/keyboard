```
export ZEPHYR_TOOLCHAIN_VARIANT=cross-compile
export CROSS_COMPILE=/usr/bin/arm-none-eabi-

OR: 
export GNUARMEMB_TOOLCHAIN_PATH=/usr
export ZEPHYR_TOOLCHAIN_VARIANT=gnuarmemb

```

```
cmake -B build/ -GNinja -DBOARD=nrf52833 -DSYSROOT_DIR=/usr/lib/arm-none-eabi/newlib -DPython3_EXECUTABLE="$VIRTUAL_ENV/bin/pyth
on"
```
