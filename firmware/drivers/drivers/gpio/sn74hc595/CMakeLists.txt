zephyr_library()
zephyr_library_sources_ifdef(CONFIG_SN74HC595 sn74hc595.cpp)
