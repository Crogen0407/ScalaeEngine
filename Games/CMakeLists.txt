add_executable(Game WIN32 Game.cpp)   # 진입점은 Engine에서 자동으로 포함됨
target_link_libraries(Game PRIVATE Scalae::Engine)

# 지금 단계: 폴더 복사 (Resources 안의 내용물을 exe 옆으로)
add_custom_command(TARGET Game POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${CMAKE_SOURCE_DIR}/Resources"
        "$<TARGET_FILE_DIR:Game>"
)