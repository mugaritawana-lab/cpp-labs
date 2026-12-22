#include "AutoRepairShop.h"

#include <iostream>
#include <string>
#include <vector>
#include <memory>
#include <limits>
#include <stdexcept>

using namespace std;

vector<unique_ptr<Customer>> customers;
vector<unique_ptr<Vehicle>> vehicles;
vector<unique_ptr<RepairOrder>> repairOrders;

// Read text safely
string readText(const string& prompt) {
    string value;
    cout << prompt;
    getline(cin, value);
    return value;
}

// Read integer safely
int readInt(const string& prompt) {
    while (true) {
        string input;
        cout << prompt;

        if (!getline(cin, input))
            return 0;

        try {
            size_t position = 0;
            int value = stoi(input, &position);

            if (position == input.size())
                return value;
        }
        catch (...) {
        }

        cout << "Invalid number. Please try again.\n";
    }
}

Customer* findCustomer(int id) {
    for (auto& customer : customers) {
        if (customer->getId() == id)
            return customer.get();
    }
    return nullptr;
}

Vehicle* findVehicle(int id) {
    for (auto& vehicle : vehicles) {
        if (vehicle->getId() == id)
            return vehicle.get();
    }
    return nullptr;
}

RepairOrder* findRepairOrder(int id) {
    for (auto& order : repairOrders) {
        if (order->getId() == id)
            return order.get();
    }
    return nullptr;
}

// Register a customer
void registerCustomer() {
    try {
        cout << "\n--- REGISTER CUSTOMER ---\n";

        int id = readInt("Customer ID: ");

        if (findCustomer(id)) {
            cout << "Customer ID already exists.\n";
            return;
        }

        string name = readText("Customer name: ");
        string phone = readText("Phone number: ");
        string email = readText("Email address: ");

        auto customer =
            make_unique<Customer>(id, name, phone, email);

        customers.push_back(move(customer));

        cout << "Customer registered successfully.\n";
    }
    catch (const exception& error) {
        cout << "Registration failed: " << error.what() << '\n';
    }
}

// Display customers
void listCustomers() {
    cout << "\n--- CUSTOMER RECORDS ---\n";

    if (customers.empty()) {
        cout << "No customers registered.\n";
        return;
    }

    for (const auto& customer : customers) {
        cout << "ID: " << customer->getId()
             << " | Name: " << customer->getName()
             << " | Email: " << customer->getEmail()
             << " | Vehicles: " << customer->vehicleCount()
             << '\n';
    }
}

// Register a vehicle
void registerVehicle() {
    try {
        cout << "\n--- REGISTER VEHICLE ---\n";

        int id = readInt("Vehicle ID: ");

        if (findVehicle(id)) {
            cout << "Vehicle ID already exists.\n";
            return;
        }

        int customerId = readInt("Owner customer ID: ");
        Customer* owner = findCustomer(customerId);

        if (!owner) {
            cout << "Customer not found. Register the customer first.\n";
            return;
        }

        string colour = readText("Vehicle colour: ");
        int mileage = readInt("Mileage: ");

        cout << "\nVehicle brand details\n";
        string brandName = readText("Brand: ");
        string country = readText("Brand country: ");
        string website = readText("Brand website: ");

        cout << "\nVehicle model details\n";
        string modelName = readText("Model: ");
        int year = readInt("Production year: ");
        string engine = readText("Engine type: ");

        cout << "\nRegistration details\n";
        string registrationNumber =
            readText("Registration number: ");
        string registrationCountry =
            readText("Registration country: ");
        string expiry =
            readText("Registration expiry date: ");

        VehicleBrand brand(brandName, country, website);
        VehicleModel model(modelName, year, engine);

        VehicleRegistration registration(
            registrationNumber,
            registrationCountry,
            expiry
        );

        auto vehicle = make_unique<Vehicle>(
            id, colour, mileage, brand, model, registration
        );

        vehicle->assignOwner(owner);
        owner->addVehicle(vehicle.get());

        vehicles.push_back(move(vehicle));

        cout << "Vehicle registered successfully.\n";
    }
    catch (const exception& error) {
        cout << "Vehicle registration failed: "
             << error.what() << '\n';
    }
}

// Display vehicles
void listVehicles() {
    cout << "\n--- VEHICLE RECORDS ---\n";

    if (vehicles.empty()) {
        cout << "No vehicles registered.\n";
        return;
    }

    for (const auto& vehicle : vehicles) {
        Customer* owner = vehicle->getOwner();

        cout << "Vehicle ID: " << vehicle->getId()
             << " | Colour: " << vehicle->getColour()
             << " | Mileage: " << vehicle->getMileage();

        if (owner)
            cout << " | Owner: " << owner->getName();

        cout << '\n';
    }
}

// Create a repair order
void createRepairOrder() {
    try {
        cout << "\n--- CREATE REPAIR ORDER ---\n";

        int id = readInt("Repair order ID: ");

        if (findRepairOrder(id)) {
            cout << "Repair order ID already exists.\n";
            return;
        }

        int customerId = readInt("Customer ID: ");
        Customer* customer = findCustomer(customerId);

        if (!customer) {
            cout << "Customer not found.\n";
            return;
        }

        int vehicleId = readInt("Vehicle ID: ");
        Vehicle* vehicle = findVehicle(vehicleId);

        if (!vehicle || vehicle->getOwner() != customer) {
            cout << "Vehicle not found for this customer.\n";
            return;
        }

        string description =
            readText("Repair description: ");

        auto order = make_unique<RepairOrder>(
            id, description, customer, vehicle
        );

        repairOrders.push_back(move(order));

        cout << "Repair order created successfully.\n";
    }
    catch (const exception& error) {
        cout << "Could not create repair order: "
             << error.what() << '\n';
    }
}

// Display repair orders
void listRepairOrders() {
    cout << "\n--- REPAIR ORDERS ---\n";

    if (repairOrders.empty()) {
        cout << "No repair orders available.\n";
        return;
    }

    for (const auto& order : repairOrders) {
        cout << "Order ID: " << order->getId()
             << " | Status: " << order->getStatus()
             << " | Estimated cost: "
             << order->getEstimatedCost();

        if (order->getCustomer())
            cout << " | Customer: "
                 << order->getCustomer()->getName();

        cout << '\n';
    }
}

// Update repair order status
void updateRepairOrderStatus() {
    try {
        cout << "\n--- UPDATE REPAIR ORDER ---\n";

        int id = readInt("Repair order ID: ");
        RepairOrder* order = findRepairOrder(id);

        if (!order) {
            cout << "Repair order not found.\n";
            return;
        }

        cout << "Current status: " << order->getStatus() << '\n';

        string status = readText(
            "Enter new status (Pending, In Progress, Completed): "
        );

        order->updateStatus(status);

        cout << "Repair order status updated successfully.\n";
    }
    catch (const exception& error) {
        cout << "Update failed: " << error.what() << '\n';
    }
}

// Main menu
void displayMenu() {
    cout << "\n";
    cout << "========================================\n";
    cout << "     AUTO REPAIR SHOP MANAGEMENT\n";
    cout << "========================================\n";
    cout << "1. Register customer\n";
    cout << "2. View customers\n";
    cout << "3. Register vehicle\n";
    cout << "4. View vehicles\n";
    cout << "5. Create repair order\n";
    cout << "6. View repair orders\n";
    cout << "7. Update repair order status\n";
    cout << "0. Exit\n";
    cout << "========================================\n";
}

int main() {
    cout << "\nWelcome to the Auto Repair Shop Management System!\n";

    while (true) {
        displayMenu();

        int choice = readInt("Select an option: ");

        switch (choice) {
            case 1:
                registerCustomer();
                break;

            case 2:
                listCustomers();
                break;

            case 3:
                registerVehicle();
                break;

            case 4:
                listVehicles();
                break;

            case 5:
                createRepairOrder();
                break;

            case 6:
                listRepairOrders();
                break;

            case 7:
                updateRepairOrderStatus();
                break;

            case 0:
                cout << "\nThank you for using the system!\n";
                return 0;

            default:
                cout << "Invalid menu option. Try again.\n";
        }
    }
}
