set(SOURCES
        main.cpp
        touch/CST820.cpp
        display/LGFX.cpp
        lvgl_port.cpp
    )

idf_component_register(SRCS ${SOURCES}
                    INCLUDE_DIRS . touch display
                    REQUIRES lvgl
                    )
