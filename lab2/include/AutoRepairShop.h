
#ifndef AUTO_REPAIR_SHOP_H
#define AUTO_REPAIR_SHOP_H

#include <string>
#include <vector>
#include <cstddef>
#include <stdexcept>

// Forward declaration
class Customer;
class Vehicle;
class Employee;

// 1. CustomerProfile
class CustomerProfile {
private:
    std::string preferredContact;
    std::string notes;
    int loyaltyPoints;

public:
    CustomerProfile();

    CustomerProfile(const std::string& contact,
                    const std::string& notes,
                    int points);

    void addLoyaltyPoints(int points);
    void updateContact(const std::string& contact);
    void updateNotes(const std::string& newNotes);
    bool isPreferredCustomer() const;
    int getLoyaltyPoints() const;
};

// 2. VehicleBrand
class VehicleBrand {
private:
    std::string name;
    std::string country;
    std::string website;

public:
    VehicleBrand();

    VehicleBrand(const std::string& name,
                 const std::string& country,
                 const std::string& website);

    void updateWebsite(const std::string& newWebsite);
    bool matches(const std::string& brandName) const;
    std::string getName() const;
};

// 3. VehicleModel
class VehicleModel {
private:
    std::string name;
    int productionYear;
    std::string engineType;

public:
    VehicleModel();

    VehicleModel(const std::string& name,
                 int year,
                 const std::string& engine);

    void updateEngineType(const std::string& engine);
    bool isYearValid() const;
    std::string getName() const;
};

// 4. VehicleRegistration
class VehicleRegistration {
private:
    std::string registrationNumber;
    std::string country;
    std::string expiryDate;

public:
    VehicleRegistration();

    VehicleRegistration(const std::string& number,
                        const std::string& country,
                        const std::string& expiry);

    void updateExpiryDate(const std::string& expiry);
    bool hasRegistrationNumber() const;
    std::string getRegistrationNumber() const;
};

// 5. Vehicle
class Vehicle {
private:
    int id;
    std::string colour;
    int mileage;
    Customer* owner;

    VehicleBrand brand;
    VehicleModel model;
    VehicleRegistration registration;

public:
    Vehicle();

    Vehicle(int id, const std::string& colour, int mileage,
            const VehicleBrand& brand,
            const VehicleModel& model,
            const VehicleRegistration& registration);

    void updateMileage(int newMileage);
    void changeColour(const std::string& newColour);
    bool needsInspection() const;
    void assignOwner(Customer* customer);

    int getId() const;
    int getMileage() const;
    std::string getColour() const;
    Customer* getOwner() const;
};

// 6. Customer
class Customer {
private:
    int id;
    std::string name;
    std::string phone;
    std::string email;

    CustomerProfile profile;
    std::vector<Vehicle*> vehicles;

public:
    Customer();

    Customer(int id, const std::string& name,
             const std::string& phone,
             const std::string& email);

    void updatePhone(const std::string& newPhone);
    void updateEmail(const std::string& newEmail);
    void addVehicle(Vehicle* vehicle);
    void removeVehicle(int vehicleId);
    bool ownsVehicle(int vehicleId) const;
    std::size_t vehicleCount() const;

    int getId() const;
    std::string getName() const;
    std::string getEmail() const;

    CustomerProfile& getProfile();
    const CustomerProfile& getProfile() const;
};

// Forward declarations for staff associations
class Mechanic;
class Supplier;

// 7. Employee
class Employee {
protected:
    int id;
    std::string name;
    std::string email;
    double monthlySalary;
    bool active;

public:
    Employee();
    Employee(int id, const std::string& name,
             const std::string& email, double salary);
    virtual ~Employee() = default;

    void updateEmail(const std::string& newEmail);
    void updateSalary(double newSalary);
    void deactivate();
    void activate();
    bool isActive() const;
    double calculateAnnualSalary() const;
    virtual std::string getRole() const;

    int getId() const;
    std::string getName() const;
};

// 8. Mechanic
class Mechanic : public Employee {
private:
    std::vector<std::string> skills;
    bool available;
    int completedJobs;

public:
    Mechanic();
    Mechanic(int id, const std::string& name,
             const std::string& email, double salary);

    void addSkill(const std::string& skill);
    bool canPerform(const std::string& skill) const;
    void setAvailability(bool status);
    void completeJob();
    int getCompletedJobs() const;
    bool isAvailable() const;
    std::string getRole() const override;
};

// 9. MasterMechanic
class MasterMechanic : public Mechanic {
private:
    int yearsExperience;
    int maximumTeamSize;
    std::vector<Mechanic*> supervisedMechanics;

public:
    MasterMechanic();
    MasterMechanic(int id, const std::string& name,
                   const std::string& email, double salary,
                   int experience, int teamSize);

    void superviseMechanic(Mechanic* mechanic);
    bool canSuperviseMore() const;
    int getTeamSize() const;
    int getYearsExperience() const;
    std::string getRole() const override;
};

// 10. ServiceAdvisor
class ServiceAdvisor : public Employee {
private:
    double commissionRate;
    int appointmentsHandled;
    std::vector<Customer*> assignedCustomers;

public:
    ServiceAdvisor();
    ServiceAdvisor(int id, const std::string& name,
                   const std::string& email, double salary,
                   double commission);

    void assignCustomer(Customer* customer);
    double calculateCommission(double serviceValue) const;
    void recordAppointment();
    int getAppointmentsHandled() const;
    std::size_t getCustomerCount() const;
    std::string getRole() const override;
};

// 11. PartsManager
class PartsManager : public Employee {
private:
    int minimumStockLevel;
    double inventoryBudget;
    std::vector<Supplier*> suppliers;

public:
    PartsManager();
    PartsManager(int id, const std::string& name,
                 const std::string& email, double salary,
                 int stockLevel, double budget);

    void addSupplier(Supplier* supplier);
    bool isStockLow(int currentStock) const;
    bool canPurchase(double amount) const;
    void updateBudget(double newBudget);
    std::size_t getSupplierCount() const;
    std::string getRole() const override;
};

// 12. Cashier
class Cashier : public Employee {
private:
    int transactionsProcessed;
    double dailyTotal;
    Customer* lastServedCustomer;

public:
    Cashier();
    Cashier(int id, const std::string& name,
            const std::string& email, double salary);

    void processTransaction(double amount);
    void assignCustomer(Customer* customer);
    void resetDailyTotal();
    double getDailyTotal() const;
    int getTransactionsProcessed() const;
    std::string getRole() const override;
};

// Forward declarations for repair management
class WorkshopManager;
class RepairOrder;
class ServiceRequest;
class DiagnosticReport;
class Inspection;
class RepairTask;
class Service;
class ServiceCategory;

// 13. WorkshopManager
class WorkshopManager : public Employee {
private:
    int yearsExperience;
    double monthlyBudget;
    int managedOrders;
    std::vector<RepairOrder*> repairOrders;

public:
    WorkshopManager();

    WorkshopManager(int id, const std::string& name,
                    const std::string& email, double salary,
                    int experience, double budget);

    void assignRepairOrder(RepairOrder* order);
    void recordCompletedOrder();
    bool canApproveExpense(double amount) const;
    void updateMonthlyBudget(double budget);
    int getManagedOrders() const;
    int getYearsExperience() const;
    std::size_t getRepairOrderCount() const;
    std::string getRole() const override;
};

// 14. RepairOrder
class RepairOrder {
private:
    int id;
    std::string description;
    std::string status;
    double estimatedCost;
    Customer* customer;
    Vehicle* vehicle;
    Mechanic* assignedMechanic;

public:
    RepairOrder();

    RepairOrder(int id, const std::string& description,
                Customer* customer, Vehicle* vehicle);

    void assignMechanic(Mechanic* mechanic);
    void updateStatus(const std::string& newStatus);
    void updateEstimatedCost(double cost);
    bool isCompleted() const;
    bool isAssigned() const;
    int getId() const;
    std::string getStatus() const;
    double getEstimatedCost() const;
    Customer* getCustomer() const;
    Vehicle* getVehicle() const;
};

// 15. ServiceRequest
class ServiceRequest {
private:
    int id;
    std::string requestedService;
    std::string priority;
    std::string notes;
    Customer* customer;
    Vehicle* vehicle;

public:
    ServiceRequest();

    ServiceRequest(int id, const std::string& service,
                   const std::string& priority,
                   Customer* customer, Vehicle* vehicle);

    void updatePriority(const std::string& priority);
    void updateNotes(const std::string& notes);
    bool isUrgent() const;
    bool hasCustomer() const;
    int getId() const;
    std::string getRequestedService() const;
    std::string getPriority() const;
};

// 16. DiagnosticReport
class DiagnosticReport {
private:
    int id;
    std::string findings;
    std::string recommendedAction;
    bool criticalIssue;
    Mechanic* preparedBy;
    Vehicle* vehicle;

public:
    DiagnosticReport();

    DiagnosticReport(int id, const std::string& findings,
                     const std::string& recommendation,
                     Mechanic* mechanic, Vehicle* vehicle);

    void markCritical();
    void updateFindings(const std::string& findings);
    void updateRecommendation(const std::string& recommendation);
    bool requiresImmediateAttention() const;
    int getId() const;
    std::string getFindings() const;
    std::string getRecommendation() const;
};

// 17. Inspection
class Inspection {
private:
    int id;
    std::string inspectionDate;
    bool passed;
    std::vector<std::string> issues;
    Mechanic* inspector;
    Vehicle* vehicle;

public:
    Inspection();

    Inspection(int id, const std::string& date,
               Mechanic* inspector, Vehicle* vehicle);

    void addIssue(const std::string& issue);
    void markPassed();
    void markFailed();
    bool isPassed() const;
    bool hasIssues() const;
    std::size_t getIssueCount() const;
    int getId() const;
};

// 18. RepairTask
class RepairTask {
private:
    int id;
    std::string description;
    double laborHours;
    bool completed;
    Mechanic* assignedMechanic;
    RepairOrder* repairOrder;

public:
    RepairTask();

    RepairTask(int id, const std::string& description,
               double laborHours, RepairOrder* order);

    void assignMechanic(Mechanic* mechanic);
    void completeTask();
    void updateLaborHours(double hours);
    bool isCompleted() const;
    double calculateLaborCost(double hourlyRate) const;
    int getId() const;
    std::string getDescription() const;
};

// 19. Service
class Service {
private:
    int id;
    std::string name;
    std::string description;
    double basePrice;
    double estimatedHours;
    ServiceCategory* category;

public:
    Service();

    Service(int id, const std::string& name,
            const std::string& description,
            double price, double hours,
            ServiceCategory* category);

    void updatePrice(double price);
    void updateEstimatedHours(double hours);
    double calculatePrice(double taxRate) const;
    bool isAffordable(double budget) const;
    int getId() const;
    std::string getName() const;
    double getBasePrice() const;
};

// 20. ServiceCategory
class ServiceCategory {
private:
    int id;
    std::string name;
    std::string description;
    std::vector<Service*> services;

public:
    ServiceCategory();

    ServiceCategory(int id, const std::string& name,
                    const std::string& description);

    void addService(Service* service);
    bool containsService(int serviceId) const;
    std::size_t getServiceCount() const;
    void updateDescription(const std::string& description);
    int getId() const;
    std::string getName() const;
};
class PartCategory;

class LaborOperation {
private:
    int id;
    std::string name;
    std::string description;
    double hourlyRate;
    double estimatedHours;

public:
    LaborOperation();
    LaborOperation(int id, const std::string& name,
                   const std::string& description,
                   double hourlyRate, double estimatedHours);

    void updateRate(double newRate);
    void updateHours(double hours);
    double calculateCost() const;
    bool isWithinBudget(double budget) const;
    bool matchesName(const std::string& searchName) const;
    int getId() const;
    std::string getName() const;
};

class WorkBay {
private:
    int id;
    std::string name;
    std::string location;
    bool occupied;
    double maximumVehicleWeight;
    Mechanic* assignedMechanic;

public:
    WorkBay();
    WorkBay(int id, const std::string& name,
            const std::string& location, double maximumVehicleWeight);

    bool assignMechanic(Mechanic* mechanic);
    void releaseMechanic();
    bool canAcceptVehicle(double vehicleWeight) const;
    void updateLocation(const std::string& newLocation);
    void updateMaximumWeight(double weight);
    bool isAvailable() const;
    int getId() const;
    std::string getName() const;
};

class Appointment {
private:
    int id;
    std::string date;
    std::string time;
    std::string status;
    Customer* customer;
    Vehicle* vehicle;
    ServiceAdvisor* advisor;

public:
    Appointment();
    Appointment(int id, const std::string& date,
                const std::string& time,
                Customer* customer, Vehicle* vehicle);

    void assignAdvisor(ServiceAdvisor* newAdvisor);
    void reschedule(const std::string& newDate,
                    const std::string& newTime);
    void confirm();
    void cancel();
    void complete();
    bool isConfirmed() const;
    bool involvesCustomer(const Customer* person) const;
    int getId() const;
    std::string getStatus() const;
};

class Estimate {
private:
    int id;
    double laborCost;
    double partsCost;
    double discount;
    double taxRate;
    bool approved;
    RepairOrder* repairOrder;

public:
    Estimate();
    Estimate(int id, double laborCost, double partsCost,
             double taxRate, RepairOrder* repairOrder);

    void updateLaborCost(double amount);
    void updatePartsCost(double amount);
    void applyDiscount(double amount);
    double calculateSubtotal() const;
    double calculateTax() const;
    double calculateTotal() const;
    void approve();
    void reject();
    bool isApproved() const;
    int getId() const;
};

class Invoice {
private:
    int id;
    std::string issueDate;
    std::string dueDate;
    double totalAmount;
    double amountPaid;
    bool paid;
    Customer* customer;
    RepairOrder* repairOrder;

public:
    Invoice();
    Invoice(int id, const std::string& issueDate,
            const std::string& dueDate, double totalAmount,
            Customer* customer, RepairOrder* repairOrder);

    void recordPayment(double amount);
    void updateDueDate(const std::string& newDate);
    double getOutstandingBalance() const;
    bool isOverdue(const std::string& currentDate) const;
    bool markAsPaid();
    int getId() const;
    double getTotalAmount() const;
    bool isPaid() const;
};

class Payment {
private:
    int id;
    double amount;
    std::string paymentDate;
    std::string paymentMethod;
    std::string transactionReference;
    bool successful;
    Invoice* invoice;

public:
    Payment();
    Payment(int id, double amount, const std::string& paymentDate,
            const std::string& paymentMethod, Invoice* invoice);

    void approve();
    void decline();
    void updateReference(const std::string& reference);
    bool isSuccessful() const;
    bool matchesReference(const std::string& reference) const;
    double getAmount() const;
    int getId() const;
};

class WarrantyClaim {
private:
    int id;
    std::string claimDate;
    std::string description;
    std::string status;
    double claimedAmount;
    Vehicle* vehicle;
    Invoice* invoice;

public:
    WarrantyClaim();
    WarrantyClaim(int id, const std::string& claimDate,
                  const std::string& description,
                  double claimedAmount, Vehicle* vehicle,
                  Invoice* invoice);

    void submit();
    void approve();
    void reject();
    void updateDescription(const std::string& newDescription);
    bool isApproved() const;
    bool isPending() const;
    int getId() const;
    double getClaimedAmount() const;
};

class WorkHistory {
private:
    int id;
    std::string serviceDate;
    std::string workDescription;
    double totalCost;
    Vehicle* vehicle;
    RepairOrder* repairOrder;

public:
    WorkHistory();
    WorkHistory(int id, const std::string& serviceDate,
                const std::string& workDescription,
                double totalCost, Vehicle* vehicle,
                RepairOrder* repairOrder);

    void updateDescription(const std::string& newDescription);
    void updateCost(double newCost);
    bool matchesDate(const std::string& date) const;
    bool isExpensive(double threshold) const;
    int getId() const;
    double getTotalCost() const;
    std::string getDescription() const;
};

class MechanicAssignment {
private:
    int id;
    Mechanic* mechanic;
    RepairTask* task;
    WorkBay* workBay;
    std::string assignmentDate;
    bool active;

public:
    MechanicAssignment();
    MechanicAssignment(int id, Mechanic* mechanic,
                       RepairTask* task, WorkBay* workBay,
                       const std::string& assignmentDate);

    void activate();
    void complete();
    void cancel();
    bool canStart() const;
    bool involvesMechanic(const Mechanic* person) const;
    bool involvesTask(const RepairTask* repairTask) const;
    int getId() const;
    bool isActive() const;
};

class Part {
private:
    int id;
    std::string name;
    std::string partNumber;
    std::string manufacturer;
    double unitPrice;
    int quantityInStock;
    PartCategory* category;

public:
    Part();
    Part(int id, const std::string& name,
         const std::string& partNumber,
         const std::string& manufacturer,
         double unitPrice, int quantityInStock,
         PartCategory* category);

    void updatePrice(double newPrice);
    void addStock(int quantity);
    bool removeStock(int quantity);
    bool isInStock() const;
    bool isBelowMinimum(int minimum) const;
    double calculateStockValue() const;
    bool matchesPartNumber(const std::string& number) const;
    int getId() const;
    int getQuantityInStock() const;
    double getUnitPrice() const;
};
// Class 31: PartCategory
class PartCategory {
private:
    int id;
    std::string name;
    std::string description;
    double defaultMarkup;
    bool active;

public:
    PartCategory();
    PartCategory(int id, const std::string& name,
                 const std::string& description,
                 double defaultMarkup);

    void rename(const std::string& newName);
    void updateDescription(const std::string& newDescription);
    void updateMarkup(double newMarkup);
    void activate();
    void deactivate();
    double calculateSellingPrice(double cost) const;
    bool matchesName(const std::string& categoryName) const;
    bool isActive() const;
    int getId() const;
    std::string getName() const;
};

// Class 32: Supplier
class Supplier {
private:
    int id;
    std::string name;
    std::string contactPerson;
    std::string phone;
    std::string email;
    std::string address;
    double rating;
    bool active;

public:
    Supplier();
    Supplier(int id, const std::string& name,
             const std::string& contactPerson,
             const std::string& phone,
             const std::string& email,
             const std::string& address);

    void updateContact(const std::string& phone,
                       const std::string& email);
    void updateAddress(const std::string& newAddress);
    void updateRating(double newRating);
    void activate();
    void deactivate();
    bool canSupply() const;
    bool matchesName(const std::string& supplierName) const;
    bool matchesEmail(const std::string& supplierEmail) const;
    int getId() const;
    double getRating() const;
    std::string getName() const;
};

// Class 33: PurchaseOrder
class PurchaseOrder {
private:
    int id;
    std::string orderDate;
    std::string expectedDeliveryDate;
    std::string status;
    int quantity;
    double unitPrice;
    double totalAmount;
    Supplier* supplier;
    Part* part;

public:
    PurchaseOrder();
    PurchaseOrder(int id, const std::string& orderDate,
                  const std::string& expectedDeliveryDate,
                  int quantity, double unitPrice,
                  Supplier* supplier, Part* part);

    void calculateTotal();
    void updateQuantity(int newQuantity);
    void updateUnitPrice(double newPrice);
    void confirm();
    void cancel();
    void markAsDelivered();
    bool isPending() const;
    bool isOverdue(const std::string& currentDate) const;
    bool belongsToSupplier(const Supplier* supplier) const;
    int getId() const;
    int getQuantity() const;
    double getTotalAmount() const;
    std::string getStatus() const;
};

// Class 34: GoodsReceipt
class GoodsReceipt {
private:
    int id;
    std::string receiptDate;
    int quantityReceived;
    int quantityAccepted;
    int quantityRejected;
    std::string inspectionNotes;
    PurchaseOrder* purchaseOrder;
    Supplier* supplier;

public:
    GoodsReceipt();
    GoodsReceipt(int id, const std::string& receiptDate,
                 int quantityReceived, int quantityAccepted,
                 const std::string& inspectionNotes,
                 PurchaseOrder* purchaseOrder, Supplier* supplier);

    void updateInspectionNotes(const std::string& notes);
    void acceptAll();
    void rejectAll();
    bool isFullyAccepted() const;
    bool hasRejectedItems() const;
    int calculateDifference() const;
    bool matchesPurchaseOrder(const PurchaseOrder* order) const;
    int getQuantityAccepted() const;
    int getQuantityRejected() const;
    int getId() const;
};

// Class 35: Inventory
class Inventory {
private:
    int id;
    std::string locationName;
    int totalPartTypes;
    int totalUnits;
    int minimumStockLevel;
    double totalStockValue;

public:
    Inventory();
    Inventory(int id, const std::string& locationName,
              int minimumStockLevel);

    void registerPart(const Part* part);
    void addPartStock(Part* part, int quantity);
    bool removePartStock(Part* part, int quantity);
    void updateMinimumStockLevel(int newLevel);
    void recalculateStockValue(const Part* part);
    bool needsRestocking() const;
    bool hasCapacityFor(int quantity) const;
    int getTotalUnits() const;
    int getTotalPartTypes() const;
    double getTotalStockValue() const;
    int getId() const;
};

// Forward declaration
class StorageLocation;

// Class 36: StockItem
class StockItem {
private:
    int id;
    Part* part;
    int quantity;
    int reorderLevel;
    int reservedQuantity;

public:
    StockItem();
    StockItem(int id, Part* part, int quantity, int reorderLevel);

    void addStock(int amount);
    bool removeStock(int amount);
    bool reserveStock(int amount);
    bool releaseStock(int amount);
    bool fulfillReservation(int amount);
    void updateReorderLevel(int newLevel);

    bool needsRestocking() const;
    bool hasAvailableStock(int amount) const;
    int getAvailableQuantity() const;
    int getQuantity() const;
    int getReservedQuantity() const;
    double calculateStockValue() const;
    bool belongsToPart(const Part* otherPart) const;
    int getId() const;
};

// Class 37: Warehouse
class Warehouse {
private:
    int id;
    std::string name;
    std::string address;
    int capacity;
    int currentUnits;
    Inventory* inventory;

public:
    Warehouse();
    Warehouse(int id, const std::string& name,
              const std::string& address,
              int capacity, Inventory* inventory);

    void rename(const std::string& newName);
    void updateAddress(const std::string& newAddress);
    bool storeUnits(int amount);
    bool removeUnits(int amount);
    bool hasCapacityFor(int amount) const;
    bool isEmpty() const;
    bool isFull() const;
    double calculateUtilization() const;
    int getAvailableCapacity() const;
    int getCurrentUnits() const;
    int getId() const;
    std::string getName() const;
};

// Class 38: StorageLocation
class StorageLocation {
private:
    int id;
    std::string code;
    std::string zone;
    int capacity;
    int currentUnits;
    Warehouse* warehouse;

public:
    StorageLocation();
    StorageLocation(int id, const std::string& code,
                    const std::string& zone,
                    int capacity, Warehouse* warehouse);

    void rename(const std::string& newCode);
    void changeZone(const std::string& newZone);
    bool storeUnits(int amount);
    bool removeUnits(int amount);
    bool hasSpaceFor(int amount) const;
    bool isEmpty() const;
    bool isFull() const;
    int getAvailableSpace() const;
    int getCurrentUnits() const;
    bool belongsToWarehouse(const Warehouse* other) const;
    std::string getCode() const;
    int getId() const;
};

// Class 39: StockMovement
class StockMovement {
private:
    int id;
    std::string movementDate;
    std::string movementType;
    int quantity;
    std::string reason;
    StockItem* stockItem;
    StorageLocation* source;
    StorageLocation* destination;

public:
    StockMovement();
    StockMovement(int id, const std::string& movementDate,
                  const std::string& movementType,
                  int quantity, const std::string& reason,
                  StockItem* stockItem,
                  StorageLocation* source,
                  StorageLocation* destination);

    bool execute();
    void updateReason(const std::string& newReason);
    bool isIncoming() const;
    bool isOutgoing() const;
    bool isTransfer() const;
    bool involvesLocation(const StorageLocation* location) const;
    int getQuantity() const;
    int getId() const;
    std::string getMovementType() const;
    std::string getDate() const;
};

// Class 40: PartReservation
class PartReservation {
private:
    int id;
    std::string reservationDate;
    int quantity;
    std::string status;
    StockItem* stockItem;
    RepairOrder* repairOrder;

public:
    PartReservation();
    PartReservation(int id, const std::string& reservationDate,
                    int quantity, StockItem* stockItem,
                    RepairOrder* repairOrder);

    bool reserve();
    bool release();
    bool fulfill();
    void cancel();
    bool isActive() const;
    bool isFulfilled() const;
    bool belongsToOrder(const RepairOrder* order) const;
    int getQuantity() const;
    int getId() const;
    std::string getStatus() const;
};

// ============================================================
// Classes 41-45: Workshop Tools and Equipment Management
// ============================================================

// Class 41: Tool
class Tool {
private:
    int id;
    std::string name;
    std::string serialNumber;
    std::string condition;
    bool available;
    Mechanic* assignedMechanic;

public:
    Tool();

    Tool(int id, const std::string& name,
         const std::string& serialNumber,
         const std::string& condition);

    bool assignToMechanic(Mechanic* mechanic);
    void returnTool();
    void updateCondition(const std::string& newCondition);
    void markAvailable();
    void markUnavailable();
    bool isAvailable() const;
    bool needsReplacement() const;
    bool isAssignedTo(const Mechanic* mechanic) const;
    std::string getCondition() const;
    std::string getName() const;
    std::string getSerialNumber() const;
    int getId() const;
};

// Class 42: Equipment
class Equipment {
private:
    int id;
    std::string name;
    std::string manufacturer;
    std::string status;
    double operatingHours;
    double maximumOperatingHours;
    bool operational;

public:
    Equipment();

    Equipment(int id, const std::string& name,
              const std::string& manufacturer,
              double maximumOperatingHours);

    void updateStatus(const std::string& newStatus);
    void recordOperatingHours(double hours);
    void resetOperatingHours();
    void setOperational(bool value);
    bool requiresMaintenance() const;
    bool isOperational() const;
    bool canOperateFor(double hours) const;
    double getRemainingOperatingHours() const;
    double getOperatingHours() const;
    std::string getStatus() const;
    std::string getName() const;
    int getId() const;
};

// Class 43: EquipmentMaintenance
class EquipmentMaintenance {
private:
    int id;
    std::string maintenanceDate;
    std::string description;
    std::string status;
    double cost;
    Equipment* equipment;
    Employee* technician;

public:
    EquipmentMaintenance();

    EquipmentMaintenance(int id,
                         const std::string& maintenanceDate,
                         const std::string& description,
                         Equipment* equipment,
                         Employee* technician,
                         double cost);

    void assignTechnician(Employee* newTechnician);
    void updateDescription(const std::string& newDescription);
    void updateCost(double newCost);
    bool startMaintenance();
    bool completeMaintenance();
    void cancelMaintenance();
    bool isCompleted() const;
    bool isOverdue(const std::string& currentDate) const;
    bool belongsToEquipment(const Equipment* other) const;
    double getCost() const;
    std::string getStatus() const;
    int getId() const;
};

// Class 44: EquipmentCalibration
class EquipmentCalibration {
private:
    int id;
    std::string calibrationDate;
    std::string nextCalibrationDate;
    std::string result;
    bool valid;
    Equipment* equipment;
    Employee* technician;

public:
    EquipmentCalibration();

    EquipmentCalibration(int id,
                         const std::string& calibrationDate,
                         const std::string& nextCalibrationDate,
                         Equipment* equipment,
                         Employee* technician);

    void recordResult(const std::string& newResult);
    void assignTechnician(Employee* newTechnician);
    void updateNextCalibrationDate(const std::string& newDate);
    bool approveCalibration();
    void invalidateCalibration();
    bool isCalibrationDue(const std::string& currentDate) const;
    bool isValid() const;
    bool belongsToEquipment(const Equipment* other) const;
    std::string getResult() const;
    std::string getNextCalibrationDate() const;
    int getId() const;
};

// Class 45: VehicleLift
class VehicleLift {
private:
    int id;
    std::string name;
    double maximumWeight;
    bool occupied;
    bool operational;
    Vehicle* currentVehicle;

public:
    VehicleLift();

    VehicleLift(int id, const std::string& name,
                double maximumWeight);

    bool liftVehicle(Vehicle* vehicle, double vehicleWeight);
    void lowerVehicle();
    void setOperational(bool value);
    void updateMaximumWeight(double newMaximumWeight);
    bool canLift(double vehicleWeight) const;
    bool isOccupied() const;
    bool isOperational() const;
    bool isSuitableFor(double vehicleWeight) const;
    Vehicle* getCurrentVehicle() const;
    double getMaximumWeight() const;
    std::string getName() const;
    int getId() const;
};


// ============================================================
// Classes 46-50: Diagnostics, Scheduling and Quality Control
// ============================================================

// Class 46: DiagnosticDevice
class DiagnosticDevice {
private:
    int id;
    std::string name;
    std::string manufacturer;
    std::string deviceType;
    std::string status;
    double batteryLevel;
    bool connected;
    Vehicle* connectedVehicle;

public:
    DiagnosticDevice();

    DiagnosticDevice(int id, const std::string& name,
                     const std::string& manufacturer,
                     const std::string& deviceType);

    bool connectToVehicle(Vehicle* vehicle);
    void disconnect();
    void updateBatteryLevel(double level);
    void updateStatus(const std::string& newStatus);
    bool runDiagnostic();
    bool isConnected() const;
    bool isReady() const;
    bool hasLowBattery() const;
    Vehicle* getConnectedVehicle() const;
    double getBatteryLevel() const;
    std::string getStatus() const;
    std::string getName() const;
    int getId() const;
};

// Class 47: Shift
class Shift {
private:
    int id;
    std::string name;
    std::string startTime;
    std::string endTime;
    std::string date;
    int maximumEmployees;
    int assignedEmployees;
    bool active;

public:
    Shift();

    Shift(int id, const std::string& name,
          const std::string& startTime,
          const std::string& endTime,
          const std::string& date,
          int maximumEmployees);

    bool assignEmployee();
    bool removeEmployee();
    void activate();
    void deactivate();
    void updateTimes(const std::string& newStart,
                     const std::string& newEnd);
    bool hasCapacity() const;
    bool isActive() const;
    bool containsTime(const std::string& time) const;
    int getAvailablePositions() const;
    int getAssignedEmployees() const;
    std::string getName() const;
    std::string getDate() const;
    int getId() const;
};

// Class 48: WorkSchedule
class WorkSchedule {
private:
    int id;
    std::string weekStarting;
    std::vector<Shift*> shifts;
    int maximumShifts;
    bool published;

public:
    WorkSchedule();

    WorkSchedule(int id, const std::string& weekStarting,
                 int maximumShifts);

    bool addShift(Shift* shift);
    bool removeShift(int shiftId);
    bool publish();
    void unpublish();
    bool containsShift(int shiftId) const;
    Shift* findShift(int shiftId) const;
    int countActiveShifts() const;
    int countAvailablePositions() const;
    bool hasCapacity() const;
    std::size_t getShiftCount() const;
    std::string getWeekStarting() const;
    bool isPublished() const;
    int getId() const;
};

// Class 49: QualityCheck
class QualityCheck {
private:
    int id;
    std::string inspectionDate;
    std::string description;
    std::string result;
    std::string comments;
    RepairOrder* repairOrder;
    Employee* inspector;
    bool approved;

public:
    QualityCheck();

    QualityCheck(int id, const std::string& inspectionDate,
                 const std::string& description,
                 RepairOrder* repairOrder,
                 Employee* inspector);

    void recordResult(const std::string& newResult);
    void updateComments(const std::string& newComments);
    void assignInspector(Employee* newInspector);
    bool approve();
    void reject();
    bool isApproved() const;
    bool isPassed() const;
    bool belongsToOrder(const RepairOrder* order) const;
    std::string getResult() const;
    std::string getComments() const;
    std::string getDescription() const;
    int getId() const;
};

// Class 50: CustomerFeedback
class CustomerFeedback {
private:
    int id;
    int rating;
    std::string comments;
    std::string feedbackDate;
    std::string category;
    Customer* customer;
    RepairOrder* repairOrder;
    bool reviewed;

public:
    CustomerFeedback();

    CustomerFeedback(int id, int rating,
                     const std::string& comments,
                     const std::string& feedbackDate,
                     const std::string& category,
                     Customer* customer,
                     RepairOrder* repairOrder);

    void updateRating(int newRating);
    void updateComments(const std::string& newComments);
    void markReviewed();
    void markUnreviewed();
    bool isPositive() const;
    bool isNegative() const;
    bool isReviewed() const;
    bool belongsToCustomer(const Customer* other) const;
    bool belongsToOrder(const RepairOrder* order) const;
    std::string getComments() const;
    std::string getCategory() const;
    std::string getFeedbackDate() const;
    int getRating() const;
    int getId() const;
};


// ============================================================
// CUSTOM EXCEPTION CLASSES
// ============================================================

class AutoRepairException : public std::runtime_error {
public:
    explicit AutoRepairException(const std::string& message)
        : std::runtime_error(message) {}
};

class CustomerNotFoundException : public AutoRepairException {
public:
    explicit CustomerNotFoundException(const std::string& message)
        : AutoRepairException(message) {}
};

class VehicleNotFoundException : public AutoRepairException {
public:
    explicit VehicleNotFoundException(const std::string& message)
        : AutoRepairException(message) {}
};

class InvalidVehicleDataException : public AutoRepairException {
public:
    explicit InvalidVehicleDataException(const std::string& message)
        : AutoRepairException(message) {}
};

class AppointmentConflictException : public AutoRepairException {
public:
    explicit AppointmentConflictException(const std::string& message)
        : AutoRepairException(message) {}
};

class RepairOrderNotFoundException : public AutoRepairException {
public:
    explicit RepairOrderNotFoundException(const std::string& message)
        : AutoRepairException(message) {}
};

class MechanicNotAvailableException : public AutoRepairException {
public:
    explicit MechanicNotAvailableException(const std::string& message)
        : AutoRepairException(message) {}
};

class ServiceNotFoundException : public AutoRepairException {
public:
    explicit ServiceNotFoundException(const std::string& message)
        : AutoRepairException(message) {}
};

class InsufficientPartsException : public AutoRepairException {
public:
    explicit InsufficientPartsException(const std::string& message)
        : AutoRepairException(message) {}
};

class InvalidPaymentException : public AutoRepairException {
public:
    explicit InvalidPaymentException(const std::string& message)
        : AutoRepairException(message) {}
};

class InvoiceNotFoundException : public AutoRepairException {
public:
    explicit InvoiceNotFoundException(const std::string& message)
        : AutoRepairException(message) {}
};

class EquipmentUnavailableException : public AutoRepairException {
public:
    explicit EquipmentUnavailableException(const std::string& message)
        : AutoRepairException(message) {}
};


#endif
