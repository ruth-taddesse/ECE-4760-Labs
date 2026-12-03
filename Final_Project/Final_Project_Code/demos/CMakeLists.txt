add_executable(BOWLING_DEMO EXCLUDE_FROM_ALL wired_bowling/main.c
    ${SPORTS_MODEL_SOURCES} ${SPORTS_PREVIEW_SOURCES}
    ${SPORTS_IMU_SOURCES} ${SPORTS_VGA_SOURCE})
add_executable(MPU6050_IMU EXCLUDE_FROM_ALL throw_collection/main.c
    throw_collection/bowling.c throw_collection/basketball.c throw_collection/cup_pong.c
    ${SPORTS_IMU_SOURCES} ${SPORTS_VGA_SOURCE})
foreach(target BOWLING_DEMO MPU6050_IMU)
    sports_configure_target(${target})
    sports_add_vga(${target})
    target_link_libraries(${target} pico_bootsel_via_double_reset hardware_pwm hardware_irq)
endforeach()
