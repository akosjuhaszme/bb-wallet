add_library(wallet_core STATIC
    src/BarcodeFormat.cpp
    src/Gs1.cpp
    src/EanEncoder.cpp
)
target_include_directories(wallet_core PUBLIC include)
