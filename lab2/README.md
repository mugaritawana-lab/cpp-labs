# Auto Repair Shop Management System

## 1. Project Overview

The Auto Repair Shop Management System is a C++17 object-oriented application designed to manage the daily operations of an automobile repair workshop.

The system supports customer registration, vehicle registration, repair order management, service management, employee management, inventory management, appointments, estimates, invoices, payments and equipment maintenance.

The application provides an interactive console interface and uses object-oriented programming principles.

## 2. Technologies

- C++17
- CMake
- MinGW / GCC
- GoogleTest
- Doxygen
- gcovr
- Git and GitHub

## 3. Project Structure

```text
lab2_cpp/
├── include/
│   └── AutoRepairShop.h
├── src/
│   ├── AutoRepairShop.cpp
│   └── main.cpp
├── tests/
│   └── AutoRepairShopTests.cpp
├── examples/
├── docs/
├── CMakeLists.txt
├── Doxyfile
├── README.md
├── coverage.html
└── coverage-details.json
```

## 4. Main Functionalities

1. Register customers.
2. Display customer records.
3. Register vehicles.
4. Display vehicle records.
5. Create repair orders.
6. Display repair orders.
7. Update repair order status.
8. Validate input and handle exceptions.

## 5. Object-Oriented Design

The application contains more than 50 class declarations, including forward declarations, and is organized into several functional groups.

### Customer and Vehicle Management

- CustomerProfile
- VehicleBrand
- VehicleModel
- VehicleRegistration
- Vehicle
- Customer

### Employee Management

- Employee
- Mechanic
- MasterMechanic
- ServiceAdvisor
- PartsManager
- Cashier
- WorkshopManager

### Repair and Service Management

- RepairOrder
- ServiceRequest
- DiagnosticReport
- Inspection
- RepairTask
- Service
- ServiceCategory
- LaborOperation
- WorkBay

### Appointment and Financial Management

- Appointment
- Estimate
- Invoice
- Payment
- WarrantyClaim
- WorkHistory
- MechanicAssignment

### Inventory Management

- Part
- PartCategory
- Supplier
- PurchaseOrder
- GoodsReceipt
- Inventory
- StorageLocation
- StockItem
- Warehouse
- StockMovement
- PartReservation

### Equipment Management

- Tool
- Equipment
- EquipmentMaintenance
- EquipmentCalibration
- VehicleLift
- DiagnosticDevice

### Scheduling and Quality Management

- Shift
- WorkSchedule
- QualityCheck
- CustomerFeedback

### Exception Classes

The project defines custom exception types for application errors, including:

- AutoRepairException
- CustomerNotFoundException
- VehicleNotFoundException
- InvalidVehicleDataException
- AppointmentConflictException
- RepairOrderNotFoundException
- MechanicNotAvailableException
- ServiceNotFoundException
- InsufficientPartsException
- InvalidPaymentException
- InvoiceNotFoundException
- EquipmentUnavailableException

## 6. Object-Oriented Programming Principles

The project demonstrates:

- Encapsulation through private and protected data members.
- Inheritance through specialized employee classes.
- Polymorphism through virtual employee methods.
- Abstraction through domain-specific classes.
- Associations between customers, vehicles, employees, repair orders, services and inventory objects.
- Exception handling using standard and custom exceptions.
- Dynamic object lifetime management in the console application using smart pointers.

## 7. Build Instructions

Configure the project:

```powershell
cmake -S . -B build -G "MinGW Makefiles"
```

Build:

```powershell
cmake --build build --parallel
```

Run the application:

```powershell
.\build\auto_repair_cli.exe
```

## 8. Testing

The project uses GoogleTest for automated unit testing.

Run all tests:

```powershell
ctest --test-dir build --output-on-failure
```

The latest recorded test result was:

- Total tests: 259
- Passed: 259
- Failed: 0

## 9. Code Coverage

Coverage is generated using gcovr.

Latest recorded coverage:

| Metric | Result |
|---|---:|
| Line coverage | 90.3% |
| Function coverage | 89.5% |
| Branch coverage | 65.5% |

Generate the report:

```powershell
& "C:\Users\User\AppData\Local\Python\bin\python.exe" -m gcovr -r . --object-directory build-coverage --filter "src/.*" --exclude "tests/.*" --html-details coverage.html --json coverage-details.json --print-summary
```

Open the HTML report:

```powershell
Start-Process .\coverage.html
```

## 10. Documentation

The project uses Doxygen to generate source-code documentation.

Generate documentation:

```powershell
& "C:\Program Files\doxygen\bin\doxygen.exe" Doxyfile
```

The generated documentation is placed in the `docs/html` directory when HTML output is enabled.

## 11. Conclusion

The Auto Repair Shop Management System demonstrates the use of C++ object-oriented programming to model a realistic workshop environment.

It includes a collection of interacting classes, exception handling, a console interface and automated tests. The latest recorded test and coverage results demonstrate successful compilation and testing, with line coverage exceeding 90%.

