add_executable(loyalty_tests
    main.cpp
    test_barcodeformat.cpp
    test_barcodematrix.cpp
)
target_include_directories(loyalty_tests PRIVATE ${PROJECT_SOURCE_DIR}/third_party/doctest)
target_link_libraries(loyalty_tests PRIVATE loyalty_core)
add_test(NAME loyalty_tests COMMAND loyalty_tests)
