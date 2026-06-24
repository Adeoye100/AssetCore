cmake_minimum_required(VERSION 3.16)

project(AssetCore VERSION 1.0.0 LANGUAGES CXX)

# C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Qt auto-generation (MANDATORY for Qt apps)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

# Find Qt6 — all the modules you use
find_package(Qt6 REQUIRED COMPONENTS
    Core
    Gui
    Widgets
    Sql
    Charts
    PrintSupport
)

# ALL source files — ONLY files that actually exist on disk
set(SOURCES
    src/main.cpp
    src/core/database.cpp
    src/core/seed_database.cpp
    src/ui/Sidebar.cpp
    src/ui/dashboard/KpiCard.cpp
    src/services/AssetService.cpp

    src/models/assettablemodel.cpp
    src/models/assignmentmodel.cpp
    src/models/maintenancemodel.cpp

    src/ui/MainWindow.cpp
    src/core/Session.cpp
    src/services/AuthService.cpp
    src/ui/auth/LoginWindow.cpp



    src/ui/dashboard/dashboardpage.cpp

    src/ui/dashboard/ActivityFeed.cpp

    src/ui/assets/assetlistpage.cpp

    src/ui/components/toastwidget.cpp
    src/ui/components/SearchDropdown.cpp
    src/ui/components/SearchDropdown.h
    src/ui/components/searchbar.cpp
    src/ui/components/filtercombo.cpp
)

# ALL header files (AUTOMOC needs to see these)
set(HEADERS

    src/core/database.h
    src/core/seed_database.h
    src/core/AppSettings.h
    src/core/Types.h
    src/core/Theme.h
    src/services/AssetService.h

    src/models/assettablemodel.h
    src/models/assignmentmodel.h
    src/models/maintenancemodel.h

    src/ui/MainWindow.h
    src/ui/Sidebar.h

    src/ui/dashboard/dashboardpage.h
    src/ui/dashboard/KpiCard.h
    src/ui/dashboard/ActivityFeed.h

    src/ui/assets/assetlistpage.h

    src/ui/components/toastwidget.h
    src/ui/components/searchbar.h
    src/ui/components/filtercombo.h
)

# UI files (if any .ui files exist, list them here)
set(RESOURCES
    "resources/resources.qrc"
)

set(UI_FILES
    widget.ui
)

# Create ONE executable with ONE clear target name
qt_add_executable(AssetCore
    ${SOURCES}
    ${HEADERS}
    ${UI_FILES}
    ${RESOURCES}
    src/core/AppSettings.cpp
    src/core/AppSettings.h
    src/core/Types.h
    src/core/Theme.h
    src/services/CategoryService.h src/services/CategoryService.cpp
    src/services/employeeservice.h src/services/EmployeeService.cpp
    src/services/AssignmentService.h src/services/AssignmentService.cpp
    src/services/maintenanceservice.h src/services/maintenanceservice.cpp
    src/services/reportservice.h src/services/reportservice.cpp
    src/ui/TopBar.h src/ui/TopBar.cpp
    src/ui/assets/assetdetailpage.h src/ui/assets/assetdetailpage.cpp
    src/ui/assets/assetformdialog.h src/ui/assets/assetformdialog.cpp
    src/ui/assets/statusbadge.h src/ui/assets/statusbadge.cpp
    "src/ui/assignments/AssignDialog.cpp" "src/ui/assignments/AssignmentPage.cpp" "src/ui/maintenance/MaintenanceLogDialog.cpp" "src/ui/maintenance/MaintenancePage.cpp" "src/ui/reports/ReportsPage.cpp"
    "src/ui/settings/SettingsPage.cpp"
    "src/ui/dialogs/AboutDialog.cpp"
    src/ui/assignments/AssignmentPage.h
    src/ui/assignments/AssignDialog.h
    src/ui/reports/ReportsPage.h
    src/ui/maintenance/MaintenancePage.h
    src/ui/maintenance/MaintenanceLogDialog.h
    src/ui/dialogs/AboutDialog.h
    tests/test_AssetService.cpp
    tests/test_Database.cpp
)

# Link Qt libraries
target_link_libraries(AssetCore PRIVATE
    Qt6::Core
    Qt6::Gui
    Qt6::Widgets
    Qt6::Sql
    Qt6::Charts
    Qt6::PrintSupport
)

# Include directories for header search
target_include_directories(AssetCore PRIVATE
    ${CMAKE_SOURCE_DIR}/src
)
