idf_component_register(
    SRCS
        "app_main.c"
        "gpio_ctrl.c"
    INCLUDE_DIRS "."
    REQUIRES
        driver
        esp_timer
        nvs_flash
    PRIV_REQUIRES
        esp-sr
)
