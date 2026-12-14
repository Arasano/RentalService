cmake_minimum_required(VERSION 3.21)

project(RentalServiceApp VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Quick Gui Core)

qt_standard_project_setup(REQUIRES 6.5)

qt_add_executable(RentalServiceApp
    main.cpp
    src/User.h              src/User.cpp
    src/Equipment.h         src/Equipment.cpp
    src/Rental.h            src/Rental.cpp
    src/Rate.h              src/Rate.cpp
    src/ReportManager.h     src/ReportManager.cpp
    src/EquipmentModel.h    src/EquipmentModel.cpp
    src/RentalModel.h       src/RentalModel.cpp
    src/RateModel.h         src/RateModel.cpp
    src/StorageManager.h    src/StorageManager.cpp
    src/PricingStrategy.h   src/PricingStrategy.cpp
    src/AppController.h     src/AppController.cpp
)

qt_add_qml_module(RentalServiceApp
    URI RentalService
    VERSION 1.0
    QML_FILES
        Main.qml
        LoginScreen.qml
        ClientDashboard.qml
        AdminDashboard.qml
        EquipmentCatalog.qml
        RentalForm.qml
        MyRentals.qml
        AdminEquipment.qml
        AdminRentals.qml
        AdminRates.qml
        AdminReports.qml
        EquipmentCard.qml
        RentalRow.qml
)

target_link_libraries(RentalServiceApp PRIVATE
    Qt6::Quick
    Qt6::Gui
    Qt6::Core
)
