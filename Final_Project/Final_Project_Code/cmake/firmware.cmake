function(sports_configure_target target)
    target_include_directories(${target} PRIVATE
        ${PROJECT_SOURCE_DIR}/src ${PROJECT_SOURCE_DIR}/src/wireless)
    target_link_libraries(${target} pico_stdlib pico_multicore
        hardware_adc hardware_i2c hardware_clocks hardware_dma hardware_pio hardware_sync)
    pico_enable_stdio_usb(${target} 1)
    pico_enable_stdio_uart(${target} 0)
    pico_add_extra_outputs(${target})
endfunction()

function(sports_add_vga target)
    foreach(program hsync vsync rgb)
        pico_generate_pio_header(${target}
            ${PROJECT_SOURCE_DIR}/src/drivers/vga/${program}.pio)
    endforeach()
endfunction()
