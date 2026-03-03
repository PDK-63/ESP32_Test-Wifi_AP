idf_component_register(SRCS "app_http_server.c" "app_config.c" "main.c"
                    INCLUDE_DIRS ".")
target_compile_options(${COMPONENT_LIB} PRIVATE "-Wno-format")