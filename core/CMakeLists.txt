add_library(wallet_core STATIC
    src/BarcodeFormat.cpp
    src/CardValidator.cpp
    src/Gs1.cpp
    src/EanEncoder.cpp
    src/InMemoryCardRepository.cpp
    src/Code39Encoder.cpp
    src/Code128Encoder.cpp
)
target_include_directories(wallet_core PUBLIC include)
