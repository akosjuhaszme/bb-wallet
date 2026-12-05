add_library(wallet_core STATIC
    src/BarcodeFormat.cpp
    src/InMemoryCardRepository.cpp
)
target_include_directories(wallet_core PUBLIC include)
