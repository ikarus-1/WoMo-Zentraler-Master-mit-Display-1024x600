# ==============================================================================
# COMPONENT BUILD CONFIGURATION (main/CMakeLists.txt)                        ===
# SYSTEM: ESP-IDF V5.x | Registriert den HTTP-Server für das Web-Interface   ===
# by ikarus-1, alias P.Reinhardt                                             ===
# ==============================================================================

set(MAIN_REQUIRES
    mdns
    nvs_flash
    esp_wifi
    lwip
    esp_timer
    littlefs
    esp_http_server
    esp_http_client
    esp-tls
    app_update
)

if(IDF_TARGET STREQUAL "esp32p4")
    list(APPEND MAIN_REQUIRES
        esp_wifi_remote
        esp_hosted
        espressif__esp32_p4_function_ev_board
    )
else()
    list(APPEND MAIN_REQUIRES esp_wifi)
endif()

idf_component_register(
    SRCS
        "main.cpp"
        "womo_webserver.cpp"
        "MemoryManager.cpp"
        "display_bsp_bridge.c"

    INCLUDE_DIRS
        "."
        "modules"
        "modules/truma"

    REQUIRES
        ${MAIN_REQUIRES}
    EMBED_FILES "network_adapter.bin"
)





