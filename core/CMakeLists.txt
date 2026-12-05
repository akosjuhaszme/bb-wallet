add_library(wallet_core STATIC
    src/BarcodeFormat.cpp
    src/Code39Encoder.cpp
)
target_include_directories(wallet_core PUBLIC include)
