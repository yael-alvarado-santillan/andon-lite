idf_component_register(
    SRCS "main.c" "botones.c" "estados.c" "torreta.c"
    INCLUDE_DIRS "."
    PRIV_REQUIRES esp_driver_gpio esp_timer
)
