cmake_minimum_required(VERSION 3.16)
project(OOP_CPP_GUI LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

set(ROOT "${CMAKE_CURRENT_SOURCE_DIR}/..")
add_executable(oop_gui MACOSX_BUNDLE
    main.cpp
    MainWindow.cpp MainWindow.h
    MembershipPage.cpp
    CustomerPage.cpp
    OwnerPage.cpp
    GuiHelpers.h
    ${ROOT}/Shivani/product/Product.cpp
    ${ROOT}/Shivani/product/ProductManager.cpp
    ${ROOT}/Shravani/customer/Customer.cpp
    ${ROOT}/Shravani/customer/CustomerManager.cpp
    ${ROOT}/Aditi/discounts/DiscountPolicy.cpp
    ${ROOT}/Aditi/discounts/PercentageDiscount.cpp
    ${ROOT}/Aditi/discounts/QuantityDiscount.cpp
    ${ROOT}/Aditi/discounts/MembershipDiscount.cpp
    ${ROOT}/Shivani/cart/CartItem.cpp
    ${ROOT}/Shivani/cart/Cart.cpp
    ${ROOT}/Harsh/pricing/PricingEngine.cpp
    ${ROOT}/Harsh/storage/FileManager.cpp
)
target_include_directories(oop_gui PRIVATE
    ${ROOT}/Shravani/app
    ${ROOT}/Shravani/customer
    ${ROOT}/Aditi/discounts
    ${ROOT}/Shivani/cart
    ${ROOT}/Shivani/product
    ${ROOT}/Harsh/pricing
    ${ROOT}/Harsh/storage
)
# Always load project CSV data from the OOP_CP root.
target_compile_definitions(oop_gui PRIVATE OOP_PROJECT_ROOT="${ROOT}")
target_link_libraries(oop_gui PRIVATE Qt6::Widgets)
set_target_properties(oop_gui PROPERTIES OUTPUT_NAME "OOP_Retail_GUI")
