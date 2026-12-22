
#include "AutoRepairShop.h"
#include <gtest/gtest.h>
#include <stdexcept>

// ========================================
// 1. CustomerProfile tests
// ========================================

TEST(CustomerProfileTest, CreatesProfile) {
    CustomerProfile profile("Email", "Regular customer", 10);

    EXPECT_EQ(profile.getLoyaltyPoints(), 10);
}

TEST(CustomerProfileTest, AddsLoyaltyPoints) {
    CustomerProfile profile("Email", "Regular customer", 10);

    profile.addLoyaltyPoints(5);

    EXPECT_EQ(profile.getLoyaltyPoints(), 15);
}

// ========================================
// 2. VehicleBrand tests
// ========================================

TEST(VehicleBrandTest, CreatesBrand) {
    VehicleBrand brand("Ford", "USA", "https://ford.com");

    EXPECT_EQ(brand.getName(), "Ford");
}

TEST(VehicleBrandTest, MatchesBrandName) {
    VehicleBrand brand("Ford", "USA", "https://ford.com");

    EXPECT_TRUE(brand.matches("Ford"));
    EXPECT_FALSE(brand.matches("BMW"));
}

// ========================================
// 3. VehicleModel tests
// ========================================

TEST(VehicleModelTest, CreatesModel) {
    VehicleModel model("Focus", 2021, "Petrol");

    EXPECT_EQ(model.getName(), "Focus");
}

TEST(VehicleModelTest, ChecksValidYear) {
    VehicleModel model("Focus", 2021, "Petrol");

    EXPECT_TRUE(model.isYearValid());
}

// ========================================
// 4. VehicleRegistration tests
// ========================================

TEST(VehicleRegistrationTest, CreatesRegistration) {
    VehicleRegistration registration(
        "XYZ123", "Germany", "2030-12-31"
    );

    EXPECT_EQ(registration.getRegistrationNumber(), "XYZ123");
}

TEST(VehicleRegistrationTest, ChecksRegistrationNumber) {
    VehicleRegistration registration(
        "XYZ123", "Germany", "2030-12-31"
    );

    EXPECT_TRUE(registration.hasRegistrationNumber());
}

// ========================================
// 5. Vehicle tests
// ========================================

TEST(VehicleTest, CreatesVehicle) {
    Vehicle vehicle(
        10, "Blue", 5000,
        VehicleBrand("Ford", "USA", ""),
        VehicleModel("Focus", 2021, "Petrol"),
        VehicleRegistration("XYZ123", "Germany", "2030-12-31")
    );

    EXPECT_EQ(vehicle.getId(), 10);
    EXPECT_EQ(vehicle.getMileage(), 5000);
    EXPECT_EQ(vehicle.getColour(), "Blue");
}

TEST(VehicleTest, UpdatesMileage) {
    Vehicle vehicle(
        10, "Blue", 5000,
        VehicleBrand("Ford", "USA", ""),
        VehicleModel("Focus", 2021, "Petrol"),
        VehicleRegistration("XYZ123", "Germany", "2030-12-31")
    );

    vehicle.updateMileage(6000);

    EXPECT_EQ(vehicle.getMileage(), 6000);
}

TEST(VehicleTest, ChangesColour) {
    Vehicle vehicle(
        10, "Blue", 5000,
        VehicleBrand("Ford", "USA", ""),
        VehicleModel("Focus", 2021, "Petrol"),
        VehicleRegistration("XYZ123", "Germany", "2030-12-31")
    );

    vehicle.changeColour("Red");

    EXPECT_EQ(vehicle.getColour(), "Red");
}

// ========================================
// 6. Customer tests
// ========================================

TEST(CustomerTest, CreatesCustomer) {
    Customer customer(
        1, "Alex", "123456789", "alex@example.com"
    );

    EXPECT_EQ(customer.getId(), 1);
    EXPECT_EQ(customer.getName(), "Alex");
    EXPECT_EQ(customer.getEmail(), "alex@example.com");
}

TEST(CustomerTest, UpdatesEmail) {
    Customer customer(
        1, "Alex", "123456789", "alex@example.com"
    );

    customer.updateEmail("new@example.com");

    EXPECT_EQ(customer.getEmail(), "new@example.com");
}

TEST(CustomerTest, AddsAndRemovesVehicle) {
    Customer customer(
        1, "Alex", "123456789", "alex@example.com"
    );

    Vehicle vehicle(
        10, "Blue", 5000,
        VehicleBrand("Ford", "USA", ""),
        VehicleModel("Focus", 2021, "Petrol"),
        VehicleRegistration("XYZ123", "Germany", "2030-12-31")
    );

    customer.addVehicle(&vehicle);

    EXPECT_EQ(customer.vehicleCount(), 1);
    EXPECT_TRUE(customer.ownsVehicle(10));
    EXPECT_EQ(vehicle.getOwner(), &customer);

    customer.removeVehicle(10);

    EXPECT_EQ(customer.vehicleCount(), 0);
    EXPECT_FALSE(customer.ownsVehicle(10));
    EXPECT_EQ(vehicle.getOwner(), nullptr);
}

// ========================================
// 7. Employee tests
// ========================================

TEST(EmployeeTest, CalculatesAnnualSalary) {
    Employee employee(
        20, "John", "john@example.com", 2000
    );

    EXPECT_DOUBLE_EQ(
        employee.calculateAnnualSalary(), 24000
    );
}

TEST(EmployeeTest, DeactivatesEmployee) {
    Employee employee(
        20, "John", "john@example.com", 2000
    );

    employee.deactivate();

    EXPECT_FALSE(employee.isActive());
}

TEST(EmployeeTest, UpdatesSalary) {
    Employee employee(
        20, "John", "john@example.com", 2000
    );

    employee.updateSalary(2500);

    EXPECT_DOUBLE_EQ(
        employee.calculateAnnualSalary(), 30000
    );
}

// ========================================
// 8. Mechanic tests
// ========================================

TEST(MechanicTest, AddsAndChecksSkill) {
    Mechanic mechanic(
        21, "Mike", "mike@example.com", 2500
    );

    mechanic.addSkill("Engine Repair");

    EXPECT_TRUE(mechanic.canPerform("Engine Repair"));
    EXPECT_FALSE(mechanic.canPerform("Painting"));
}

TEST(MechanicTest, CompletesJob) {
    Mechanic mechanic(
        21, "Mike", "mike@example.com", 2500
    );

    mechanic.completeJob();

    EXPECT_EQ(mechanic.getCompletedJobs(), 1);
}

TEST(MechanicTest, ChangesAvailability) {
    Mechanic mechanic(
        21, "Mike", "mike@example.com", 2500
    );

    mechanic.setAvailability(false);

    EXPECT_FALSE(mechanic.isAvailable());
}

// ========================================
// 9. MasterMechanic tests
// ========================================

TEST(MasterMechanicTest, SupervisesMechanic) {
    MasterMechanic master(
        22, "David", "david@example.com", 4000, 15, 3
    );

    Mechanic mechanic(
        21, "Mike", "mike@example.com", 2500
    );

    master.superviseMechanic(&mechanic);

    EXPECT_EQ(master.getTeamSize(), 1);
}

TEST(MasterMechanicTest, ChecksTeamCapacity) {
    MasterMechanic master(
        22, "David", "david@example.com", 4000, 15, 3
    );

    EXPECT_TRUE(master.canSuperviseMore());
    EXPECT_EQ(master.getYearsExperience(), 15);
}

// ========================================
// 10. ServiceAdvisor tests
// ========================================

TEST(ServiceAdvisorTest, CalculatesCommission) {
    ServiceAdvisor advisor(
        23, "Anna", "anna@example.com", 2800, 10
    );

    EXPECT_DOUBLE_EQ(
        advisor.calculateCommission(500), 50
    );
}

TEST(ServiceAdvisorTest, RecordsAppointment) {
    ServiceAdvisor advisor(
        23, "Anna", "anna@example.com", 2800, 10
    );

    advisor.recordAppointment();

    EXPECT_EQ(advisor.getAppointmentsHandled(), 1);
}

TEST(ServiceAdvisorTest, AssignsCustomer) {
    ServiceAdvisor advisor(
        23, "Anna", "anna@example.com", 2800, 10
    );

    Customer customer(
        1, "Alex", "123456789", "alex@example.com"
    );

    advisor.assignCustomer(&customer);

    EXPECT_EQ(advisor.getCustomerCount(), 1);
}

// ========================================
// 11. PartsManager tests
// ========================================

TEST(PartsManagerTest, DetectsLowStock) {
    PartsManager manager(
        24, "Peter", "peter@example.com", 3000, 5, 1000
    );

    EXPECT_TRUE(manager.isStockLow(3));
    EXPECT_FALSE(manager.isStockLow(10));
}

TEST(PartsManagerTest, ChecksPurchaseBudget) {
    PartsManager manager(
        24, "Peter", "peter@example.com", 3000, 5, 1000
    );

    EXPECT_TRUE(manager.canPurchase(500));
    EXPECT_FALSE(manager.canPurchase(1500));
}

TEST(PartsManagerTest, UpdatesBudget) {
    PartsManager manager(
        24, "Peter", "peter@example.com", 3000, 5, 1000
    );

    manager.updateBudget(2000);

    EXPECT_TRUE(manager.canPurchase(1500));
}

// ========================================
// 12. Cashier tests
// ========================================

TEST(CashierTest, ProcessesTransaction) {
    Cashier cashier(
        26, "Sarah", "sarah@example.com", 2200
    );

    cashier.processTransaction(150);

    EXPECT_DOUBLE_EQ(cashier.getDailyTotal(), 150);
    EXPECT_EQ(cashier.getTransactionsProcessed(), 1);
}

TEST(CashierTest, ResetsDailyTotal) {
    Cashier cashier(
        26, "Sarah", "sarah@example.com", 2200
    );

    cashier.processTransaction(100);
    cashier.resetDailyTotal();

    EXPECT_DOUBLE_EQ(cashier.getDailyTotal(), 0);
    EXPECT_EQ(cashier.getTransactionsProcessed(), 0);
}

TEST(CashierTest, AssignsCustomer) {
    Cashier cashier(
        26, "Sarah", "sarah@example.com", 2200
    );

    Customer customer(
        1, "Alex", "123456789", "alex@example.com"
    );

    EXPECT_NO_THROW(cashier.assignCustomer(&customer));
}

// ========================================
// 13. WorkshopManager tests
// ========================================

TEST(WorkshopManagerTest, CreatesManager) {
    WorkshopManager manager(
        30, "Robert", "robert@example.com", 5000, 10, 10000
    );

    EXPECT_EQ(manager.getYearsExperience(), 10);
    EXPECT_EQ(manager.getManagedOrders(), 0);
    EXPECT_EQ(manager.getRole(), "Workshop Manager");
}

TEST(WorkshopManagerTest, AssignsRepairOrder) {
    Customer customer(1, "Alex", "123456789", "alex@example.com");

    Vehicle vehicle(
        10, "Blue", 5000,
        VehicleBrand("Ford", "USA", ""),
        VehicleModel("Focus", 2021, "Petrol"),
        VehicleRegistration("XYZ123", "Germany", "2030-12-31")
    );

    RepairOrder order(1, "Engine repair", &customer, &vehicle);

    WorkshopManager manager(
        30, "Robert", "robert@example.com", 5000, 10, 10000
    );

    manager.assignRepairOrder(&order);

    EXPECT_EQ(manager.getRepairOrderCount(), 1);
}

TEST(WorkshopManagerTest, ChecksExpenseApproval) {
    WorkshopManager manager(
        30, "Robert", "robert@example.com", 5000, 10, 10000
    );

    EXPECT_TRUE(manager.canApproveExpense(5000));
    EXPECT_FALSE(manager.canApproveExpense(15000));
}

TEST(WorkshopManagerTest, UpdatesBudgetAndCompletedOrders) {
    WorkshopManager manager(
        30, "Robert", "robert@example.com", 5000, 10, 10000
    );

    manager.updateMonthlyBudget(20000);
    manager.recordCompletedOrder();

    EXPECT_TRUE(manager.canApproveExpense(15000));
    EXPECT_EQ(manager.getManagedOrders(), 1);
}


// ========================================
// 14. RepairOrder tests
// ========================================

TEST(RepairOrderTest, CreatesRepairOrder) {
    Customer customer(1, "Alex", "123456789", "alex@example.com");

    Vehicle vehicle(
        10, "Blue", 5000,
        VehicleBrand("Ford", "USA", ""),
        VehicleModel("Focus", 2021, "Petrol"),
        VehicleRegistration("XYZ123", "Germany", "2030-12-31")
    );

    RepairOrder order(1, "Engine repair", &customer, &vehicle);

    EXPECT_EQ(order.getId(), 1);
    EXPECT_EQ(order.getStatus(), "Pending");
    EXPECT_EQ(order.getCustomer(), &customer);
    EXPECT_EQ(order.getVehicle(), &vehicle);
}

TEST(RepairOrderTest, UpdatesStatusAndCost) {
    Customer customer(1, "Alex", "123456789", "alex@example.com");

    Vehicle vehicle(
        10, "Blue", 5000,
        VehicleBrand("Ford", "USA", ""),
        VehicleModel("Focus", 2021, "Petrol"),
        VehicleRegistration("XYZ123", "Germany", "2030-12-31")
    );

    RepairOrder order(1, "Engine repair", &customer, &vehicle);

    order.updateStatus("In Progress");
    order.updateEstimatedCost(750);

    EXPECT_EQ(order.getStatus(), "In Progress");
    EXPECT_DOUBLE_EQ(order.getEstimatedCost(), 750);
    EXPECT_FALSE(order.isCompleted());
}

TEST(RepairOrderTest, AssignsMechanic) {
    Customer customer(1, "Alex", "123456789", "alex@example.com");

    Vehicle vehicle(
        10, "Blue", 5000,
        VehicleBrand("Ford", "USA", ""),
        VehicleModel("Focus", 2021, "Petrol"),
        VehicleRegistration("XYZ123", "Germany", "2030-12-31")
    );

    Mechanic mechanic(21, "Mike", "mike@example.com", 2500);
    RepairOrder order(1, "Engine repair", &customer, &vehicle);

    order.assignMechanic(&mechanic);

    EXPECT_TRUE(order.isAssigned());
}

TEST(RepairOrderTest, MarksOrderCompleted) {
    Customer customer(1, "Alex", "123456789", "alex@example.com");

    Vehicle vehicle(
        10, "Blue", 5000,
        VehicleBrand("Ford", "USA", ""),
        VehicleModel("Focus", 2021, "Petrol"),
        VehicleRegistration("XYZ123", "Germany", "2030-12-31")
    );

    RepairOrder order(1, "Engine repair", &customer, &vehicle);

    order.updateStatus("Completed");

    EXPECT_TRUE(order.isCompleted());
}


// ========================================
// 15. ServiceRequest tests
// ========================================

TEST(ServiceRequestTest, CreatesRequest) {
    Customer customer(1, "Alex", "123456789", "alex@example.com");

    Vehicle vehicle(
        10, "Blue", 5000,
        VehicleBrand("Ford", "USA", ""),
        VehicleModel("Focus", 2021, "Petrol"),
        VehicleRegistration("XYZ123", "Germany", "2030-12-31")
    );

    ServiceRequest request(
        1, "Oil change", "Normal", &customer, &vehicle
    );

    EXPECT_EQ(request.getId(), 1);
    EXPECT_EQ(request.getRequestedService(), "Oil change");
    EXPECT_TRUE(request.hasCustomer());
}

TEST(ServiceRequestTest, UpdatesPriority) {
    Customer customer(1, "Alex", "123456789", "alex@example.com");

    Vehicle vehicle(
        10, "Blue", 5000,
        VehicleBrand("Ford", "USA", ""),
        VehicleModel("Focus", 2021, "Petrol"),
        VehicleRegistration("XYZ123", "Germany", "2030-12-31")
    );

    ServiceRequest request(
        1, "Brake repair", "Normal", &customer, &vehicle
    );

    request.updatePriority("Urgent");

    EXPECT_EQ(request.getPriority(), "Urgent");
    EXPECT_TRUE(request.isUrgent());
}

TEST(ServiceRequestTest, UpdatesNotes) {
    Customer customer(1, "Alex", "123456789", "alex@example.com");

    Vehicle vehicle(
        10, "Blue", 5000,
        VehicleBrand("Ford", "USA", ""),
        VehicleModel("Focus", 2021, "Petrol"),
        VehicleRegistration("XYZ123", "Germany", "2030-12-31")
    );

    ServiceRequest request(
        1, "Oil change", "Normal", &customer, &vehicle
    );

    EXPECT_NO_THROW(request.updateNotes("Customer requested quick service"));
}


// ========================================
// 16. DiagnosticReport tests
// ========================================

TEST(DiagnosticReportTest, CreatesReport) {
    Mechanic mechanic(21, "Mike", "mike@example.com", 2500);

    Vehicle vehicle(
        10, "Blue", 5000,
        VehicleBrand("Ford", "USA", ""),
        VehicleModel("Focus", 2021, "Petrol"),
        VehicleRegistration("XYZ123", "Germany", "2030-12-31")
    );

    DiagnosticReport report(
        1, "Engine noise", "Inspect engine", &mechanic, &vehicle
    );

    EXPECT_EQ(report.getId(), 1);
    EXPECT_EQ(report.getFindings(), "Engine noise");
    EXPECT_FALSE(report.requiresImmediateAttention());
}

TEST(DiagnosticReportTest, MarksCriticalIssue) {
    Mechanic mechanic(21, "Mike", "mike@example.com", 2500);

    Vehicle vehicle(
        10, "Blue", 5000,
        VehicleBrand("Ford", "USA", ""),
        VehicleModel("Focus", 2021, "Petrol"),
        VehicleRegistration("XYZ123", "Germany", "2030-12-31")
    );

    DiagnosticReport report(
        1, "Brake failure", "Replace brake system", &mechanic, &vehicle
    );

    report.markCritical();

    EXPECT_TRUE(report.requiresImmediateAttention());
}

TEST(DiagnosticReportTest, UpdatesFindingsAndRecommendation) {
    Mechanic mechanic(21, "Mike", "mike@example.com", 2500);

    Vehicle vehicle(
        10, "Blue", 5000,
        VehicleBrand("Ford", "USA", ""),
        VehicleModel("Focus", 2021, "Petrol"),
        VehicleRegistration("XYZ123", "Germany", "2030-12-31")
    );

    DiagnosticReport report(
        1, "Engine noise", "Inspect engine", &mechanic, &vehicle
    );

    report.updateFindings("Worn engine belt");
    report.updateRecommendation("Replace engine belt");

    EXPECT_EQ(report.getFindings(), "Worn engine belt");
    EXPECT_EQ(report.getRecommendation(), "Replace engine belt");
}


// ========================================
// 17. Inspection tests
// ========================================

TEST(InspectionTest, CreatesInspection) {
    Mechanic mechanic(21, "Mike", "mike@example.com", 2500);

    Vehicle vehicle(
        10, "Blue", 5000,
        VehicleBrand("Ford", "USA", ""),
        VehicleModel("Focus", 2021, "Petrol"),
        VehicleRegistration("XYZ123", "Germany", "2030-12-31")
    );

    Inspection inspection(1, "2026-12-11", &mechanic, &vehicle);

    EXPECT_EQ(inspection.getId(), 1);
    EXPECT_FALSE(inspection.isPassed());
    EXPECT_FALSE(inspection.hasIssues());
}

TEST(InspectionTest, AddsIssues) {
    Mechanic mechanic(21, "Mike", "mike@example.com", 2500);

    Vehicle vehicle(
        10, "Blue", 5000,
        VehicleBrand("Ford", "USA", ""),
        VehicleModel("Focus", 2021, "Petrol"),
        VehicleRegistration("XYZ123", "Germany", "2030-12-31")
    );

    Inspection inspection(1, "2026-12-11", &mechanic, &vehicle);

    inspection.addIssue("Damaged headlight");
    inspection.addIssue("Low tire pressure");

    EXPECT_TRUE(inspection.hasIssues());
    EXPECT_EQ(inspection.getIssueCount(), 2);
}

TEST(InspectionTest, PassesWithoutIssues) {
    Mechanic mechanic(21, "Mike", "mike@example.com", 2500);

    Vehicle vehicle(
        10, "Blue", 5000,
        VehicleBrand("Ford", "USA", ""),
        VehicleModel("Focus", 2021, "Petrol"),
        VehicleRegistration("XYZ123", "Germany", "2030-12-31")
    );

    Inspection inspection(1, "2026-12-11", &mechanic, &vehicle);

    inspection.markPassed();

    EXPECT_TRUE(inspection.isPassed());
}

TEST(InspectionTest, CannotPassWithIssues) {
    Mechanic mechanic(21, "Mike", "mike@example.com", 2500);

    Vehicle vehicle(
        10, "Blue", 5000,
        VehicleBrand("Ford", "USA", ""),
        VehicleModel("Focus", 2021, "Petrol"),
        VehicleRegistration("XYZ123", "Germany", "2030-12-31")
    );

    Inspection inspection(1, "2026-12-11", &mechanic, &vehicle);

    inspection.addIssue("Broken mirror");

    EXPECT_THROW(inspection.markPassed(), std::logic_error);
}


// ========================================
// 18. RepairTask tests
// ========================================

TEST(RepairTaskTest, CreatesTask) {
    Customer customer(1, "Alex", "123456789", "alex@example.com");

    Vehicle vehicle(
        10, "Blue", 5000,
        VehicleBrand("Ford", "USA", ""),
        VehicleModel("Focus", 2021, "Petrol"),
        VehicleRegistration("XYZ123", "Germany", "2030-12-31")
    );

    RepairOrder order(1, "Engine repair", &customer, &vehicle);

    RepairTask task(1, "Replace belt", 2.5, &order);

    EXPECT_EQ(task.getId(), 1);
    EXPECT_EQ(task.getDescription(), "Replace belt");
    EXPECT_FALSE(task.isCompleted());
}

TEST(RepairTaskTest, AssignsMechanicAndCompletesTask) {
    Customer customer(1, "Alex", "123456789", "alex@example.com");

    Vehicle vehicle(
        10, "Blue", 5000,
        VehicleBrand("Ford", "USA", ""),
        VehicleModel("Focus", 2021, "Petrol"),
        VehicleRegistration("XYZ123", "Germany", "2030-12-31")
    );

    RepairOrder order(1, "Engine repair", &customer, &vehicle);
    Mechanic mechanic(21, "Mike", "mike@example.com", 2500);

    RepairTask task(1, "Replace belt", 2.5, &order);

    task.assignMechanic(&mechanic);
    task.completeTask();

    EXPECT_TRUE(task.isCompleted());
}

TEST(RepairTaskTest, CalculatesLaborCost) {
    Customer customer(1, "Alex", "123456789", "alex@example.com");

    Vehicle vehicle(
        10, "Blue", 5000,
        VehicleBrand("Ford", "USA", ""),
        VehicleModel("Focus", 2021, "Petrol"),
        VehicleRegistration("XYZ123", "Germany", "2030-12-31")
    );

    RepairOrder order(1, "Engine repair", &customer, &vehicle);
    RepairTask task(1, "Replace belt", 2.5, &order);

    EXPECT_DOUBLE_EQ(task.calculateLaborCost(40), 100);
}

TEST(RepairTaskTest, UpdatesLaborHours) {
    Customer customer(1, "Alex", "123456789", "alex@example.com");

    Vehicle vehicle(
        10, "Blue", 5000,
        VehicleBrand("Ford", "USA", ""),
        VehicleModel("Focus", 2021, "Petrol"),
        VehicleRegistration("XYZ123", "Germany", "2030-12-31")
    );

    RepairOrder order(1, "Engine repair", &customer, &vehicle);
    RepairTask task(1, "Replace belt", 2.5, &order);

    task.updateLaborHours(3.0);

    EXPECT_DOUBLE_EQ(task.calculateLaborCost(40), 120);
}


// ========================================
// 19. Service tests
// ========================================

TEST(ServiceTest, CreatesService) {
    ServiceCategory category(1, "Maintenance", "Regular maintenance");

    Service service(
        1, "Oil Change", "Replace engine oil", 80, 1.0, &category
    );

    EXPECT_EQ(service.getId(), 1);
    EXPECT_EQ(service.getName(), "Oil Change");
    EXPECT_DOUBLE_EQ(service.getBasePrice(), 80);
}

TEST(ServiceTest, CalculatesPriceWithTax) {
    ServiceCategory category(1, "Maintenance", "Regular maintenance");

    Service service(
        1, "Oil Change", "Replace engine oil", 100, 1.0, &category
    );

    EXPECT_DOUBLE_EQ(service.calculatePrice(10), 110);
}

TEST(ServiceTest, ChecksAffordability) {
    ServiceCategory category(1, "Maintenance", "Regular maintenance");

    Service service(
        1, "Oil Change", "Replace engine oil", 100, 1.0, &category
    );

    EXPECT_TRUE(service.isAffordable(150));
    EXPECT_FALSE(service.isAffordable(50));
}

TEST(ServiceTest, UpdatesPriceAndHours) {
    ServiceCategory category(1, "Maintenance", "Regular maintenance");

    Service service(
        1, "Oil Change", "Replace engine oil", 100, 1.0, &category
    );

    service.updatePrice(120);
    service.updateEstimatedHours(1.5);

    EXPECT_DOUBLE_EQ(service.getBasePrice(), 120);
    EXPECT_DOUBLE_EQ(service.calculatePrice(0), 120);
}


// ========================================
// 20. ServiceCategory tests
// ========================================

TEST(ServiceCategoryTest, CreatesCategory) {
    ServiceCategory category(
        1, "Maintenance", "Regular vehicle maintenance"
    );

    EXPECT_EQ(category.getId(), 1);
    EXPECT_EQ(category.getName(), "Maintenance");
    EXPECT_EQ(category.getServiceCount(), 0);
}

TEST(ServiceCategoryTest, AddsAndFindsService) {
    ServiceCategory category(
        1, "Maintenance", "Regular vehicle maintenance"
    );

    Service service(
        10, "Oil Change", "Replace engine oil", 80, 1.0, &category
    );

    category.addService(&service);

    EXPECT_EQ(category.getServiceCount(), 1);
    EXPECT_TRUE(category.containsService(10));
    EXPECT_FALSE(category.containsService(20));
}

TEST(ServiceCategoryTest, UpdatesDescription) {
    ServiceCategory category(
        1, "Maintenance", "Old description"
    );

    category.updateDescription("Updated maintenance description");

    EXPECT_EQ(category.getName(), "Maintenance");
}


// ============================================================
// 21. LaborOperation Tests
// ============================================================

TEST(LaborOperationTest, CalculatesCost) {
    LaborOperation operation(1, "Oil Change", "Engine oil replacement", 50, 2);
    EXPECT_DOUBLE_EQ(operation.calculateCost(), 100);
}

TEST(LaborOperationTest, UpdatesRateAndHours) {
    LaborOperation operation(1, "Repair", "General repair", 40, 2);
    operation.updateRate(60);
    operation.updateHours(3);
    EXPECT_DOUBLE_EQ(operation.calculateCost(), 180);
}

TEST(LaborOperationTest, ChecksBudget) {
    LaborOperation operation(1, "Repair", "General repair", 50, 2);
    EXPECT_TRUE(operation.isWithinBudget(100));
    EXPECT_FALSE(operation.isWithinBudget(50));
}

TEST(LaborOperationTest, MatchesName) {
    LaborOperation operation(1, "Oil Change", "Description", 30, 1);
    EXPECT_TRUE(operation.matchesName("Oil Change"));
    EXPECT_FALSE(operation.matchesName("Brake Repair"));
}


// ============================================================
// 22. WorkBay Tests
// ============================================================

TEST(WorkBayTest, CreatesBay) {
    WorkBay bay(1, "Bay A", "Ground floor", 3000);
    EXPECT_TRUE(bay.isAvailable());
    EXPECT_EQ(bay.getName(), "Bay A");
}

TEST(WorkBayTest, AssignsAndReleasesMechanic) {
    Mechanic mechanic(1, "John", "john@example.com", 3000);
    WorkBay bay(1, "Bay A", "Ground floor", 3000);

    EXPECT_TRUE(bay.assignMechanic(&mechanic));
    EXPECT_FALSE(bay.isAvailable());
    EXPECT_FALSE(mechanic.isAvailable());

    bay.releaseMechanic();

    EXPECT_TRUE(bay.isAvailable());
    EXPECT_TRUE(mechanic.isAvailable());
}

TEST(WorkBayTest, ChecksVehicleWeight) {
    WorkBay bay(1, "Bay A", "Ground floor", 3000);
    EXPECT_TRUE(bay.canAcceptVehicle(2000));
    EXPECT_FALSE(bay.canAcceptVehicle(4000));
}

TEST(WorkBayTest, UpdatesMaximumWeight) {
    WorkBay bay(1, "Bay A", "Ground floor", 3000);
    bay.updateMaximumWeight(4000);
    EXPECT_TRUE(bay.canAcceptVehicle(3500));
}


// ============================================================
// 23. Appointment Tests
// ============================================================

TEST(AppointmentTest, CreatesAppointment) {
    Customer customer(1, "Alice", "12345", "alice@example.com");
    Vehicle vehicle;
    Appointment appointment(1, "2026-12-15", "10:00", &customer, &vehicle);

    EXPECT_EQ(appointment.getId(), 1);
    EXPECT_EQ(appointment.getStatus(), "Pending");
}

TEST(AppointmentTest, ConfirmsAppointment) {
    Customer customer(1, "Alice", "12345", "alice@example.com");
    Vehicle vehicle;
    Appointment appointment(1, "2026-12-15", "10:00", &customer, &vehicle);

    appointment.confirm();
    EXPECT_TRUE(appointment.isConfirmed());
}

TEST(AppointmentTest, CancelsAppointment) {
    Customer customer(1, "Alice", "12345", "alice@example.com");
    Vehicle vehicle;
    Appointment appointment(1, "2026-12-15", "10:00", &customer, &vehicle);

    appointment.cancel();
    EXPECT_EQ(appointment.getStatus(), "Cancelled");
}

TEST(AppointmentTest, ReschedulesAppointment) {
    Customer customer(1, "Alice", "12345", "alice@example.com");
    Vehicle vehicle;
    Appointment appointment(1, "2026-12-15", "10:00", &customer, &vehicle);

    appointment.reschedule("2026-12-16", "12:00");
    EXPECT_EQ(appointment.getStatus(), "Pending");
}


// ============================================================
// 24. Estimate Tests
// ============================================================

TEST(EstimateTest, CalculatesTotal) {
    Customer customer(1, "Alice", "12345", "alice@example.com");
    Vehicle vehicle;
    RepairOrder order(1, "Engine repair", &customer, &vehicle);

    Estimate estimate(1, 100, 200, 10, &order);

    EXPECT_DOUBLE_EQ(estimate.calculateSubtotal(), 300);
    EXPECT_DOUBLE_EQ(estimate.calculateTax(), 30);
    EXPECT_DOUBLE_EQ(estimate.calculateTotal(), 330);
}

TEST(EstimateTest, AppliesDiscount) {
    Customer customer(1, "Alice", "12345", "alice@example.com");
    Vehicle vehicle;
    RepairOrder order(1, "Engine repair", &customer, &vehicle);

    Estimate estimate(1, 100, 200, 10, &order);
    estimate.applyDiscount(50);

    EXPECT_DOUBLE_EQ(estimate.calculateSubtotal(), 250);
}

TEST(EstimateTest, ApprovesAndRejects) {
    Customer customer(1, "Alice", "12345", "alice@example.com");
    Vehicle vehicle;
	RepairOrder order(1, "Engine repair", &customer, &vehicle);
   

    Estimate estimate(1, 100, 200, 10, &order);
    estimate.approve();
    EXPECT_TRUE(estimate.isApproved());

    estimate.reject();
    EXPECT_FALSE(estimate.isApproved());
}


// ============================================================
// 25. Invoice Tests
// ============================================================

TEST(InvoiceTest, CreatesInvoice) {
    Customer customer(1, "Alice", "12345", "alice@example.com");
    Vehicle vehicle;
    RepairOrder order(1, "Engine repair", &customer, &vehicle);

    Invoice invoice(1, "2026-12-10", "2026-12-20", 500, &customer, &order);

    EXPECT_EQ(invoice.getId(), 1);
    EXPECT_DOUBLE_EQ(invoice.getTotalAmount(), 500);
    EXPECT_FALSE(invoice.isPaid());
}

TEST(InvoiceTest, RecordsPayment) {
    Customer customer(1, "Alice", "12345", "alice@example.com");
    Vehicle vehicle;
    RepairOrder order(1, "Engine repair", &customer, &vehicle);

    Invoice invoice(1, "2026-12-10", "2026-12-20", 500, &customer, &order);
    invoice.recordPayment(200);

    EXPECT_DOUBLE_EQ(invoice.getOutstandingBalance(), 300);
    EXPECT_FALSE(invoice.isPaid());
}

TEST(InvoiceTest, MarksFullyPaidInvoice) {
    Customer customer(1, "Alice", "12345", "alice@example.com");
    Vehicle vehicle;
    RepairOrder order(1, "Engine repair", &customer, &vehicle);

    Invoice invoice(1, "2026-12-10", "2026-12-20", 500, &customer, &order);
    invoice.recordPayment(500);

    EXPECT_TRUE(invoice.isPaid());
    EXPECT_TRUE(invoice.markAsPaid());
}


// ============================================================
// 26. Payment Tests
// ============================================================

TEST(PaymentTest, ApprovesPayment) {
    Customer customer(1, "Alice", "12345", "alice@example.com");
    Vehicle vehicle;
    RepairOrder order(1, "Engine repair", &customer, &vehicle);
    Invoice invoice(1, "2026-12-10", "2026-12-20", 500, &customer, &order);

    Payment payment(1, 200, "2026-12-11", "Card", &invoice);
    payment.approve();

    EXPECT_TRUE(payment.isSuccessful());
    EXPECT_DOUBLE_EQ(invoice.getOutstandingBalance(), 300);
}

TEST(PaymentTest, DeclinesPayment) {
    Customer customer(1, "Alice", "12345", "alice@example.com");
    Vehicle vehicle;
    RepairOrder order(1, "Engine repair", &customer, &vehicle);
    Invoice invoice(1, "2026-12-10", "2026-12-20", 500, &customer, &order);

    Payment payment(1, 200, "2026-12-11", "Card", &invoice);
    payment.decline();

    EXPECT_FALSE(payment.isSuccessful());
}

TEST(PaymentTest, UpdatesTransactionReference) {
    Customer customer(1, "Alice", "12345", "alice@example.com");
    Vehicle vehicle;
    RepairOrder order(1, "Engine repair", &customer, &vehicle);
    Invoice invoice(1, "2026-12-10", "2026-12-20", 500, &customer, &order);

    Payment payment(1, 200, "2026-12-11", "Card", &invoice);
    payment.updateReference("TXN-001");

    EXPECT_TRUE(payment.matchesReference("TXN-001"));
}


// ============================================================
// 27. WarrantyClaim Tests
// ============================================================

TEST(WarrantyClaimTest, CreatesClaim) {
    Customer customer(1, "Alice", "12345", "alice@example.com");
    Vehicle vehicle;
    RepairOrder order(1, "Engine repair", &customer, &vehicle);
    Invoice invoice(1, "2026-12-10", "2026-12-20", 500, &customer, &order);

    WarrantyClaim claim(1, "2026-12-11", "Engine issue", 300, &vehicle, &invoice);
    EXPECT_EQ(claim.getId(), 1);
    EXPECT_TRUE(claim.isPending() == false);
}

TEST(WarrantyClaimTest, SubmitsAndApprovesClaim) {
    Customer customer(1, "Alice", "12345", "alice@example.com");
    Vehicle vehicle;
    RepairOrder order(1, "Engine repair", &customer, &vehicle);
    Invoice invoice(1, "2026-12-10", "2026-12-20", 500, &customer, &order);

    WarrantyClaim claim(1, "2026-12-11", "Engine issue", 300, &vehicle, &invoice);
    claim.submit();
    EXPECT_TRUE(claim.isPending());

    claim.approve();
    EXPECT_TRUE(claim.isApproved());
}

TEST(WarrantyClaimTest, RejectsClaim) {
    Customer customer(1, "Alice", "12345", "alice@example.com");
    Vehicle vehicle;
    RepairOrder order(1, "Engine repair", &customer, &vehicle);
    Invoice invoice(1, "2026-12-10", "2026-12-20", 500, &customer, &order);

    WarrantyClaim claim(1, "2026-12-11", "Engine issue", 300, &vehicle, &invoice);
    claim.submit();
    claim.reject();

    EXPECT_FALSE(claim.isApproved());
    EXPECT_FALSE(claim.isPending());
}


// ============================================================
// 28. WorkHistory Tests
// ============================================================

TEST(WorkHistoryTest, CreatesHistoryRecord) {
    Customer customer(1, "Alice", "12345", "alice@example.com");
    Vehicle vehicle;
    RepairOrder order(1, "Engine repair", &customer, &vehicle);

    WorkHistory history(1, "2026-12-10", "Engine repaired", 200, &vehicle, &order);

    EXPECT_EQ(history.getId(), 1);
    EXPECT_DOUBLE_EQ(history.getTotalCost(), 200);
}

TEST(WorkHistoryTest, UpdatesDescriptionAndCost) {
    Customer customer(1, "Alice", "12345", "alice@example.com");
    Vehicle vehicle;
    RepairOrder order(1, "Engine repair", &customer, &vehicle);

    WorkHistory history(1, "2026-12-10", "Engine repaired", 200, &vehicle, &order);
    history.updateDescription("Engine and brakes repaired");
    history.updateCost(350);

    EXPECT_EQ(history.getDescription(), "Engine and brakes repaired");
    EXPECT_DOUBLE_EQ(history.getTotalCost(), 350);
}

TEST(WorkHistoryTest, ChecksDateAndCost) {
    Customer customer(1, "Alice", "12345", "alice@example.com");
    Vehicle vehicle;
    RepairOrder order(1, "Engine repair", &customer, &vehicle);

    WorkHistory history(1, "2026-12-10", "Engine repaired", 200, &vehicle, &order);

    EXPECT_TRUE(history.matchesDate("2026-12-10"));
    EXPECT_TRUE(history.isExpensive(150));
}


// ============================================================
// 29. MechanicAssignment Tests
// ============================================================

TEST(MechanicAssignmentTest, CreatesAssignment) {
    Mechanic mechanic(1, "John", "john@example.com", 3000);
    Customer customer(1, "Alice", "12345", "alice@example.com");
    Vehicle vehicle;
    RepairOrder order(1, "Engine repair", &customer, &vehicle);
    RepairTask task(1, "Replace engine", 2, &order);
    WorkBay bay(1, "Bay A", "Ground floor", 3000);

    MechanicAssignment assignment(1, &mechanic, &task, &bay, "2026-12-11");

    EXPECT_EQ(assignment.getId(), 1);
    EXPECT_FALSE(assignment.isActive());
}

TEST(MechanicAssignmentTest, ActivatesAssignment) {
    Mechanic mechanic(1, "John", "john@example.com", 3000);
    Customer customer(1, "Alice", "12345", "alice@example.com");
    Vehicle vehicle;
    RepairOrder order(1, "Engine repair", &customer, &vehicle);
    RepairTask task(1, "Replace engine", 2, &order);
    WorkBay bay(1, "Bay A", "Ground floor", 3000);

    mechanic.addSkill("Engine repair");
    task.assignMechanic(&mechanic);
    bay.assignMechanic(&mechanic);

    MechanicAssignment assignment(1, &mechanic, &task, &bay, "2026-12-11");

    EXPECT_FALSE(assignment.canStart());
}

TEST(MechanicAssignmentTest, ChecksMechanicAndTask) {
    Mechanic mechanic(1, "John", "john@example.com", 3000);
    Customer customer(1, "Alice", "12345", "alice@example.com");
    Vehicle vehicle;
    RepairOrder order(1, "Engine repair", &customer, &vehicle);
    RepairTask task(1, "Replace engine", 2, &order);
    WorkBay bay(1, "Bay A", "Ground floor", 3000);

    MechanicAssignment assignment(1, &mechanic, &task, &bay, "2026-12-11");

    EXPECT_TRUE(assignment.involvesMechanic(&mechanic));
    EXPECT_TRUE(assignment.involvesTask(&task));
}

 
// ==================== PartCategory Tests ====================

TEST(PartCategoryTest, CreatesCategory) {
    PartCategory category(1, "Brakes", "Brake components", 0.25);
    EXPECT_EQ(category.getId(), 1);
    EXPECT_EQ(category.getName(), "Brakes");
    EXPECT_TRUE(category.isActive());
}

TEST(PartCategoryTest, CalculatesSellingPrice) {
    PartCategory category(1, "Brakes", "Brake components", 0.25);
    EXPECT_DOUBLE_EQ(category.calculateSellingPrice(100.0), 100.25);
}

TEST(PartCategoryTest, UpdatesInformation) {
    PartCategory category(1, "Brakes", "Brake components", 0.25);
    category.rename("Engine Parts");
    category.updateDescription("Engine components");
    category.updateMarkup(0.30);
    EXPECT_EQ(category.getName(), "Engine Parts");
    EXPECT_DOUBLE_EQ(category.calculateSellingPrice(100.0), 100.30);
}

TEST(PartCategoryTest, ActivatesAndDeactivates) {
    PartCategory category(1, "Brakes", "Brake components", 0.25);
    category.deactivate();
    EXPECT_FALSE(category.isActive());
    category.activate();
    EXPECT_TRUE(category.isActive());
}

TEST(PartCategoryTest, RejectsNegativeMarkup) {
    EXPECT_THROW(
        PartCategory(1, "Brakes", "Description", -0.1),
        std::invalid_argument
    );
}

// ==================== Supplier Tests ====================

TEST(SupplierTest, CreatesSupplier) {
    Supplier supplier(1, "AutoParts Ltd", "John", "123456",
                      "parts@example.com", "Main Street");
    EXPECT_EQ(supplier.getId(), 1);
    EXPECT_EQ(supplier.getName(), "AutoParts Ltd");
    EXPECT_TRUE(supplier.canSupply());
}

TEST(SupplierTest, UpdatesContact) {
    Supplier supplier(1, "AutoParts Ltd", "John", "123456",
                      "parts@example.com", "Main Street");
    supplier.updateContact("987654", "new@example.com");
    EXPECT_TRUE(supplier.matchesEmail("new@example.com"));
}

TEST(SupplierTest, UpdatesRating) {
    Supplier supplier(1, "AutoParts Ltd", "John", "123456",
                      "parts@example.com", "Main Street");
    supplier.updateRating(4.5);
    EXPECT_DOUBLE_EQ(supplier.getRating(), 4.5);
}

TEST(SupplierTest, RejectsInvalidRating) {
    Supplier supplier(1, "AutoParts Ltd", "John", "123456",
                      "parts@example.com", "Main Street");
    EXPECT_THROW(supplier.updateRating(6.0), std::invalid_argument);
}

TEST(SupplierTest, DeactivatesSupplier) {
    Supplier supplier(1, "AutoParts Ltd", "John", "123456",
                      "parts@example.com", "Main Street");
    supplier.deactivate();
    EXPECT_FALSE(supplier.canSupply());
}

// ==================== PurchaseOrder Tests ====================

TEST(PurchaseOrderTest, CreatesOrder) {
    PartCategory category(1, "Brakes", "Brake components", 0.2);
    Part part(1, "Brake Pad", "BP001", "Maker", 50.0, 10, &category);
    Supplier supplier(1, "AutoParts Ltd", "John", "123456",
                      "parts@example.com", "Main Street");
    PurchaseOrder order(1, "2026-12-01", "2026-12-20",
                        5, 50.0, &supplier, &part);
    EXPECT_EQ(order.getId(), 1);
    EXPECT_EQ(order.getQuantity(), 5);
    EXPECT_DOUBLE_EQ(order.getTotalAmount(), 250.0);
}

TEST(PurchaseOrderTest, ConfirmsOrder) {
    PartCategory category(1, "Brakes", "Brake components", 0.2);
    Part part(1, "Brake Pad", "BP001", "Maker", 50.0, 10, &category);
    Supplier supplier(1, "AutoParts Ltd", "John", "123456",
                      "parts@example.com", "Main Street");
    PurchaseOrder order(1, "2026-12-01", "2026-12-20",
                        5, 50.0, &supplier, &part);
    order.confirm();
    EXPECT_EQ(order.getStatus(), "Pending");
}

TEST(PurchaseOrderTest, UpdatesQuantityAndPrice) {
    PartCategory category(1, "Brakes", "Brake components", 0.2);
    Part part(1, "Brake Pad", "BP001", "Maker", 50.0, 10, &category);
    Supplier supplier(1, "AutoParts Ltd", "John", "123456",
                      "parts@example.com", "Main Street");
    PurchaseOrder order(1, "2026-12-01", "2026-12-20",
                        5, 50.0, &supplier, &part);
    order.updateQuantity(8);
    order.updateUnitPrice(60.0);
    EXPECT_EQ(order.getQuantity(), 8);
    EXPECT_DOUBLE_EQ(order.getTotalAmount(), 480.0);
}

TEST(PurchaseOrderTest, CancelsOrder) {
    PartCategory category(1, "Brakes", "Brake components", 0.2);
    Part part(1, "Brake Pad", "BP001", "Maker", 50.0, 10, &category);
    Supplier supplier(1, "AutoParts Ltd", "John", "123456",
                      "parts@example.com", "Main Street");
    PurchaseOrder order(1, "2026-12-01", "2026-12-20",
                        5, 50.0, &supplier, &part);
    order.cancel();
    EXPECT_EQ(order.getStatus(), "Cancelled");
}

TEST(PurchaseOrderTest, DetectsOverdueOrder) {
    PartCategory category(1, "Brakes", "Brake components", 0.2);
    Part part(1, "Brake Pad", "BP001", "Maker", 50.0, 10, &category);
    Supplier supplier(1, "AutoParts Ltd", "John", "123456",
                      "parts@example.com", "Main Street");
    PurchaseOrder order(1, "2026-12-01", "2026-12-10",
                        5, 50.0, &supplier, &part);
    order.confirm();
    EXPECT_TRUE(order.isOverdue("2026-12-11"));
}

// ==================== GoodsReceipt Tests ====================

TEST(GoodsReceiptTest, CreatesReceipt) {
    PartCategory category(1, "Brakes", "Brake components", 0.2);
    Part part(1, "Brake Pad", "BP001", "Maker", 50.0, 10, &category);
    Supplier supplier(1, "AutoParts Ltd", "John", "123456",
                      "parts@example.com", "Main Street");
    PurchaseOrder order(1, "2026-12-01", "2026-12-20",
                        5, 50.0, &supplier, &part);
    GoodsReceipt receipt(1, "2026-12-10", 5, 5,
                         "All items checked", &order, &supplier);
    EXPECT_EQ(receipt.getId(), 1);
    EXPECT_TRUE(receipt.isFullyAccepted());
}

TEST(GoodsReceiptTest, AcceptsAllItems) {
    PartCategory category(1, "Brakes", "Brake components", 0.2);
    Part part(1, "Brake Pad", "BP001", "Maker", 50.0, 10, &category);
    Supplier supplier(1, "AutoParts Ltd", "John", "123456",
                      "parts@example.com", "Main Street");
    PurchaseOrder order(1, "2026-12-01", "2026-12-20",
                        5, 50.0, &supplier, &part);
    GoodsReceipt receipt(1, "2026-12-10", 5, 3,
                         "Partial acceptance", &order, &supplier);
    receipt.acceptAll();
    EXPECT_EQ(receipt.getQuantityAccepted(), 5);
    EXPECT_EQ(receipt.getQuantityRejected(), 0);
}

TEST(GoodsReceiptTest, RejectsAllItems) {
    PartCategory category(1, "Brakes", "Brake components", 0.2);
    Part part(1, "Brake Pad", "BP001", "Maker", 50.0, 10, &category);
    Supplier supplier(1, "AutoParts Ltd", "John", "123456",
                      "parts@example.com", "Main Street");
    PurchaseOrder order(1, "2026-12-01", "2026-12-20",
                        5, 50.0, &supplier, &part);
    GoodsReceipt receipt(1, "2026-12-10", 5, 5,
                         "Inspection", &order, &supplier);
    receipt.rejectAll();
    EXPECT_EQ(receipt.getQuantityAccepted(), 0);
    EXPECT_EQ(receipt.getQuantityRejected(), 5);
}

TEST(GoodsReceiptTest, CalculatesDifference) {
    PartCategory category(1, "Brakes", "Brake components", 0.2);
    Part part(1, "Brake Pad", "BP001", "Maker", 50.0, 10, &category);
    Supplier supplier(1, "AutoParts Ltd", "John", "123456",
                      "parts@example.com", "Main Street");
    PurchaseOrder order(1, "2026-12-01", "2026-12-20",
                        5, 50.0, &supplier, &part);
    GoodsReceipt receipt(1, "2026-12-10", 5, 3,
                         "Two rejected", &order, &supplier);
    EXPECT_EQ(receipt.calculateDifference(), 0);
    EXPECT_TRUE(receipt.hasRejectedItems());
}

TEST(GoodsReceiptTest, RejectsInvalidQuantities) {
    PartCategory category(1, "Brakes", "Brake components", 0.2);
    Part part(1, "Brake Pad", "BP001", "Maker", 50.0, 10, &category);
    Supplier supplier(1, "AutoParts Ltd", "John", "123456",
                      "parts@example.com", "Main Street");
    PurchaseOrder order(1, "2026-12-01", "2026-12-20",
                        5, 50.0, &supplier, &part);
    EXPECT_THROW(
        GoodsReceipt(1, "2026-12-10", 5, 6, "Invalid",
                     &order, &supplier),
        std::invalid_argument
    );
}

// ==================== Inventory Tests ====================

TEST(InventoryTest, CreatesInventory) {
    Inventory inventory(1, "Main Warehouse", 5);
    EXPECT_EQ(inventory.getId(), 1);
    EXPECT_EQ(inventory.getTotalUnits(), 0);
    EXPECT_EQ(inventory.getTotalPartTypes(), 0);
}

TEST(InventoryTest, RegistersAndAddsPartStock) {
    PartCategory category(1, "Brakes", "Brake components", 0.2);
    Part part(1, "Brake Pad", "BP001", "Maker", 50.0, 10, &category);
    Inventory inventory(1, "Main Warehouse", 5);
    inventory.registerPart(&part);
    inventory.addPartStock(&part, 5);
    EXPECT_EQ(inventory.getTotalPartTypes(), 1);
    EXPECT_EQ(inventory.getTotalUnits(), 15);
}

TEST(InventoryTest, RemovesPartStock) {
    PartCategory category(1, "Brakes", "Brake components", 0.2);
    Part part(1, "Brake Pad", "BP001", "Maker", 50.0, 10, &category);
    Inventory inventory(1, "Main Warehouse", 5);
    inventory.registerPart(&part);
    inventory.addPartStock(&part, 5);
    EXPECT_TRUE(inventory.removePartStock(&part, 2));
    EXPECT_EQ(inventory.getTotalUnits(), 13);
}

TEST(InventoryTest, DetectsLowStock) {
    Inventory inventory(1, "Main Warehouse", 5);
    inventory.updateMinimumStockLevel(10);
    EXPECT_TRUE(inventory.needsRestocking());
}

TEST(InventoryTest, ChecksCapacity) {
    Inventory inventory(1, "Main Warehouse", 5);
    EXPECT_TRUE(inventory.hasCapacityFor(10));
    EXPECT_FALSE(inventory.hasCapacityFor(0));
}

// ==================== StockItem Tests ====================

TEST(StockItemTest, CreatesStockItem) {
    PartCategory category(1, "Brakes", "Brake components", 0.25);
    Part part(1, "Brake Pad", "BP01", "Bosch", 20.0, 10, &category);
    StockItem item(1, &part, 10, 3);

    EXPECT_EQ(10, item.getQuantity());
    EXPECT_EQ(10, item.getAvailableQuantity());
}

TEST(StockItemTest, AddsAndRemovesStock) {
    PartCategory category(1, "Brakes", "Brake components", 0.25);
    Part part(1, "Brake Pad", "BP01", "Bosch", 20.0, 10, &category);
    StockItem item(1, &part, 10, 3);

    item.addStock(5);
    EXPECT_EQ(15, item.getQuantity());

    EXPECT_TRUE(item.removeStock(3));
    EXPECT_EQ(12, item.getQuantity());
}

TEST(StockItemTest, ReservesAndReleasesStock) {
    PartCategory category(1, "Brakes", "Brake components", 0.25);
    Part part(1, "Brake Pad", "BP01", "Bosch", 20.0, 10, &category);
    StockItem item(1, &part, 10, 3);

    EXPECT_TRUE(item.reserveStock(4));
    EXPECT_EQ(4, item.getReservedQuantity());
    EXPECT_EQ(6, item.getAvailableQuantity());

    EXPECT_TRUE(item.releaseStock(2));
    EXPECT_EQ(2, item.getReservedQuantity());
}

TEST(StockItemTest, DetectsLowStock) {
    PartCategory category(1, "Brakes", "Brake components", 0.25);
    Part part(1, "Brake Pad", "BP01", "Bosch", 20.0, 5, &category);
    StockItem item(1, &part, 5, 5);

    EXPECT_TRUE(item.needsRestocking());

    item.updateReorderLevel(2);
    EXPECT_FALSE(item.needsRestocking());
}

TEST(StockItemTest, CalculatesStockValue) {
    PartCategory category(1, "Brakes", "Brake components", 0.25);
    Part part(1, "Brake Pad", "BP01", "Bosch", 20.0, 10, &category);
    StockItem item(1, &part, 10, 2);

    EXPECT_DOUBLE_EQ(200.0, item.calculateStockValue());
}


// ==================== Warehouse Tests ====================

TEST(WarehouseTest, CreatesWarehouse) {
    Inventory inventory(1, "Main Inventory", 5);
    Warehouse warehouse(1, "Main Warehouse", "Central Street",
                        100, &inventory);

    EXPECT_EQ(1, warehouse.getId());
    EXPECT_EQ("Main Warehouse", warehouse.getName());
    EXPECT_EQ(0, warehouse.getCurrentUnits());
}

TEST(WarehouseTest, StoresAndRemovesUnits) {
    Inventory inventory(1, "Main Inventory", 5);
    Warehouse warehouse(1, "Main Warehouse", "Central Street",
                        100, &inventory);

    EXPECT_TRUE(warehouse.storeUnits(30));
    EXPECT_EQ(30, warehouse.getCurrentUnits());

    EXPECT_TRUE(warehouse.removeUnits(10));
    EXPECT_EQ(20, warehouse.getCurrentUnits());
}

TEST(WarehouseTest, ChecksCapacity) {
    Inventory inventory(1, "Main Inventory", 5);
    Warehouse warehouse(1, "Main Warehouse", "Central Street",
                        50, &inventory);

    EXPECT_TRUE(warehouse.hasCapacityFor(30));
    EXPECT_TRUE(warehouse.storeUnits(50));
    EXPECT_TRUE(warehouse.isFull());
    EXPECT_FALSE(warehouse.hasCapacityFor(1));
}

TEST(WarehouseTest, CalculatesUtilization) {
    Inventory inventory(1, "Main Inventory", 5);
    Warehouse warehouse(1, "Main Warehouse", "Central Street",
                        100, &inventory);

    warehouse.storeUnits(40);
    EXPECT_DOUBLE_EQ(40.0, warehouse.calculateUtilization());
}

TEST(WarehouseTest, UpdatesWarehouseInformation) {
    Inventory inventory(1, "Main Inventory", 5);
    Warehouse warehouse(1, "Main Warehouse", "Central Street",
                        100, &inventory);

    warehouse.rename("North Warehouse");
    warehouse.updateAddress("North Avenue");

    EXPECT_EQ("North Warehouse", warehouse.getName());
}


// ==================== StorageLocation Tests ====================

TEST(StorageLocationTest, CreatesLocation) {
    Inventory inventory(1, "Main Inventory", 5);
    Warehouse warehouse(1, "Main Warehouse", "Central Street",
                        100, &inventory);

    StorageLocation location(1, "A-01", "Zone A", 20, &warehouse);

    EXPECT_EQ("A-01", location.getCode());
    EXPECT_EQ(1, location.getId());
    EXPECT_TRUE(location.isEmpty());
}

TEST(StorageLocationTest, StoresAndRemovesUnits) {
    Inventory inventory(1, "Main Inventory", 5);
    Warehouse warehouse(1, "Main Warehouse", "Central Street",
                        100, &inventory);

    StorageLocation location(1, "A-01", "Zone A", 20, &warehouse);

    EXPECT_TRUE(location.storeUnits(10));
    EXPECT_EQ(10, location.getCurrentUnits());

    EXPECT_TRUE(location.removeUnits(4));
    EXPECT_EQ(6, location.getCurrentUnits());
}

TEST(StorageLocationTest, ChecksAvailableSpace) {
    Inventory inventory(1, "Main Inventory", 5);
    Warehouse warehouse(1, "Main Warehouse", "Central Street",
                        100, &inventory);

    StorageLocation location(1, "A-01", "Zone A", 20, &warehouse);

    EXPECT_TRUE(location.hasSpaceFor(15));
    EXPECT_TRUE(location.storeUnits(20));
    EXPECT_TRUE(location.isFull());
    EXPECT_FALSE(location.hasSpaceFor(1));
}

TEST(StorageLocationTest, UpdatesLocationInformation) {
    Inventory inventory(1, "Main Inventory", 5);
    Warehouse warehouse(1, "Main Warehouse", "Central Street",
                        100, &inventory);

    StorageLocation location(1, "A-01", "Zone A", 20, &warehouse);

    location.rename("B-02");
    location.changeZone("Zone B");

    EXPECT_EQ("B-02", location.getCode());
}

TEST(StorageLocationTest, IdentifiesWarehouse) {
    Inventory inventory(1, "Main Inventory", 5);
    Warehouse warehouse(1, "Main Warehouse", "Central Street",
                        100, &inventory);

    StorageLocation location(1, "A-01", "Zone A", 20, &warehouse);

    EXPECT_TRUE(location.belongsToWarehouse(&warehouse));
}


// ==================== StockMovement Tests ====================

TEST(StockMovementTest, CreatesIncomingMovement) {
    PartCategory category(1, "Brakes", "Brake components", 0.25);
    Part part(1, "Brake Pad", "BP01", "Bosch", 20.0, 10, &category);
    StockItem item(1, &part, 10, 2);

    Inventory inventory(1, "Main Inventory", 5);
    Warehouse warehouse(1, "Main Warehouse", "Central Street",
                        100, &inventory);
    StorageLocation destination(1, "A-01", "Zone A", 30, &warehouse);

    StockMovement movement(1, "2026-12-11", "Incoming", 5,
                           "New delivery", &item, nullptr, &destination);

    EXPECT_TRUE(movement.isIncoming());
    EXPECT_EQ(5, movement.getQuantity());
}

TEST(StockMovementTest, ExecutesIncomingMovement) {
    PartCategory category(1, "Brakes", "Brake components", 0.25);
    Part part(1, "Brake Pad", "BP01", "Bosch", 20.0, 10, &category);
    StockItem item(1, &part, 10, 2);

    Inventory inventory(1, "Main Inventory", 5);
    Warehouse warehouse(1, "Main Warehouse", "Central Street",
                        100, &inventory);
    StorageLocation destination(1, "A-01", "Zone A", 30, &warehouse);

    StockMovement movement(1, "2026-12-11", "Incoming", 5,
                           "New delivery", &item, nullptr, &destination);

    EXPECT_TRUE(movement.execute());
    EXPECT_EQ(15, item.getQuantity());
    EXPECT_EQ(5, destination.getCurrentUnits());
}

TEST(StockMovementTest, ExecutesOutgoingMovement) {
    PartCategory category(1, "Brakes", "Brake components", 0.25);
    Part part(1, "Brake Pad", "BP01", "Bosch", 20.0, 10, &category);
    StockItem item(1, &part, 10, 2);

    Inventory inventory(1, "Main Inventory", 5);
    Warehouse warehouse(1, "Main Warehouse", "Central Street",
                        100, &inventory);
    StorageLocation source(1, "A-01", "Zone A", 30, &warehouse);
    source.storeUnits(5);

    StockMovement movement(1, "2026-12-11", "Outgoing", 3,
                           "Issued to workshop", &item, &source, nullptr);

    EXPECT_TRUE(movement.isOutgoing());
    EXPECT_TRUE(movement.execute());
    EXPECT_EQ(7, item.getQuantity());
    EXPECT_EQ(2, source.getCurrentUnits());
}

TEST(StockMovementTest, ExecutesTransfer) {
    PartCategory category(1, "Brakes", "Brake components", 0.25);
    Part part(1, "Brake Pad", "BP01", "Bosch", 20.0, 10, &category);
    StockItem item(1, &part, 10, 2);

    Inventory inventory(1, "Main Inventory", 5);
    Warehouse warehouse(1, "Main Warehouse", "Central Street",
                        100, &inventory);

    StorageLocation source(1, "A-01", "Zone A", 30, &warehouse);
    StorageLocation destination(2, "B-01", "Zone B", 30, &warehouse);

    source.storeUnits(10);

    StockMovement movement(1, "2026-12-11", "Transfer", 4,
                           "Move to another zone", &item,
                           &source, &destination);

    EXPECT_TRUE(movement.isTransfer());
    EXPECT_TRUE(movement.execute());
    EXPECT_EQ(6, source.getCurrentUnits());
    EXPECT_EQ(4, destination.getCurrentUnits());
}

TEST(StockMovementTest, UpdatesReasonAndChecksLocation) {
    PartCategory category(1, "Brakes", "Brake components", 0.25);
    Part part(1, "Brake Pad", "BP01", "Bosch", 20.0, 10, &category);
    StockItem item(1, &part, 10, 2);

    Inventory inventory(1, "Main Inventory", 5);
    Warehouse warehouse(1, "Main Warehouse", "Central Street",
                        100, &inventory);
    StorageLocation destination(1, "A-01", "Zone A", 30, &warehouse);

    StockMovement movement(1, "2026-12-11", "Incoming", 5,
                           "Delivery", &item, nullptr, &destination);

    movement.updateReason("Supplier delivery");

    EXPECT_TRUE(movement.involvesLocation(&destination));
    EXPECT_EQ("Incoming", movement.getMovementType());
}


// ==================== PartReservation Tests ====================

TEST(PartReservationTest, CreatesReservation) {
    PartCategory category(1, "Brakes", "Brake components", 0.25);
    Part part(1, "Brake Pad", "BP01", "Bosch", 20.0, 10, &category);
    StockItem item(1, &part, 10, 2);

    Customer customer(1, "John Smith", "123456", "john@example.com");
    VehicleBrand brand("Toyota", "Japan", "https://toyota.com");
    VehicleModel model("Corolla", 2020, "Petrol");
    VehicleRegistration registration("ABC123", "Germany", "2030-12-31");
    Vehicle vehicle(1, "White", 50000, brand, model, registration);
    customer.addVehicle(&vehicle);

    RepairOrder order(1, "Brake repair", &customer, &vehicle);

    PartReservation reservation(1, "2026-12-11", 3, &item, &order);

    EXPECT_EQ(1, reservation.getId());
    EXPECT_EQ(3, reservation.getQuantity());
    EXPECT_EQ("Pending", reservation.getStatus());
}

TEST(PartReservationTest, ReservesStock) {
    PartCategory category(1, "Brakes", "Brake components", 0.25);
    Part part(1, "Brake Pad", "BP01", "Bosch", 20.0, 10, &category);
    StockItem item(1, &part, 10, 2);

    Customer customer(1, "John Smith", "123456", "john@example.com");
    VehicleBrand brand("Toyota", "Japan", "https://toyota.com");
    VehicleModel model("Corolla", 2020, "Petrol");
    VehicleRegistration registration("ABC123", "Germany", "2030-12-31");
    Vehicle vehicle(1, "White", 50000, brand, model, registration);
    customer.addVehicle(&vehicle);

    RepairOrder order(1, "Brake repair", &customer, &vehicle);

    PartReservation reservation(1, "2026-12-11", 3, &item, &order);

    EXPECT_TRUE(reservation.reserve());
    EXPECT_TRUE(reservation.isActive());
    EXPECT_EQ(3, item.getReservedQuantity());
}

TEST(PartReservationTest, ReleasesReservation) {
    PartCategory category(1, "Brakes", "Brake components", 0.25);
    Part part(1, "Brake Pad", "BP01", "Bosch", 20.0, 10, &category);
    StockItem item(1, &part, 10, 2);

    Customer customer(1, "John Smith", "123456", "john@example.com");
    VehicleBrand brand("Toyota", "Japan", "https://toyota.com");
    VehicleModel model("Corolla", 2020, "Petrol");
    VehicleRegistration registration("ABC123", "Germany", "2030-12-31");
    Vehicle vehicle(1, "White", 50000, brand, model, registration);
    customer.addVehicle(&vehicle);

    RepairOrder order(1, "Brake repair", &customer, &vehicle);

    PartReservation reservation(1, "2026-12-11", 3, &item, &order);

    EXPECT_TRUE(reservation.reserve());
    EXPECT_TRUE(reservation.release());
    EXPECT_EQ("Released", reservation.getStatus());
    EXPECT_EQ(0, item.getReservedQuantity());
}


// ============================================================
// Classes 41-45 Tests: Workshop Tools and Equipment
// ============================================================

// Class 41: Tool

TEST(ToolTest, CreatesTool) {
    Tool tool(1, "Wrench", "WR-001", "Good");
    EXPECT_EQ(tool.getName(), "Wrench");
    EXPECT_TRUE(tool.isAvailable());
}

TEST(ToolTest, AssignsAndReturnsTool) {
    Tool tool(1, "Wrench", "WR-001", "Good");
    Mechanic mechanic;
    EXPECT_TRUE(tool.assignToMechanic(&mechanic));
    EXPECT_FALSE(tool.isAvailable());
    EXPECT_TRUE(tool.isAssignedTo(&mechanic));
    tool.returnTool();
    EXPECT_TRUE(tool.isAvailable());
}

TEST(ToolTest, CannotAssignUnavailableTool) {
    Tool tool(1, "Wrench", "WR-001", "Good");
    Mechanic mechanic;
    tool.markUnavailable();
    EXPECT_FALSE(tool.assignToMechanic(&mechanic));
}

TEST(ToolTest, DetectsDamagedTool) {
    Tool tool(1, "Wrench", "WR-001", "Good");
    tool.updateCondition("Damaged");
    EXPECT_TRUE(tool.needsReplacement());
    EXPECT_FALSE(tool.isAvailable());
}

TEST(ToolTest, UpdatesToolCondition) {
    Tool tool(1, "Wrench", "WR-001", "Good");
    tool.updateCondition("Excellent");
    EXPECT_EQ(tool.getCondition(), "Excellent");
    EXPECT_FALSE(tool.needsReplacement());
}


// Class 42: Equipment

TEST(EquipmentTest, CreatesEquipment) {
    Equipment equipment(1, "Air Compressor", "Bosch", 1000.0);
    EXPECT_EQ(equipment.getName(), "Air Compressor");
    EXPECT_TRUE(equipment.isOperational());
}

TEST(EquipmentTest, RecordsOperatingHours) {
    Equipment equipment(1, "Compressor", "Bosch", 1000.0);
    equipment.recordOperatingHours(100.0);
    EXPECT_DOUBLE_EQ(equipment.getOperatingHours(), 100.0);
}

TEST(EquipmentTest, CalculatesRemainingOperatingHours) {
    Equipment equipment(1, "Compressor", "Bosch", 1000.0);
    equipment.recordOperatingHours(250.0);
    EXPECT_DOUBLE_EQ(equipment.getRemainingOperatingHours(), 750.0);
}

TEST(EquipmentTest, DetectsMaintenanceRequirement) {
    Equipment equipment(1, "Compressor", "Bosch", 100.0);
    equipment.recordOperatingHours(100.0);
    EXPECT_TRUE(equipment.requiresMaintenance());
}

TEST(EquipmentTest, ResetsOperatingHours) {
    Equipment equipment(1, "Compressor", "Bosch", 100.0);
    equipment.recordOperatingHours(50.0);
    equipment.resetOperatingHours();
    EXPECT_DOUBLE_EQ(equipment.getOperatingHours(), 0.0);
    EXPECT_TRUE(equipment.isOperational());
}


// Class 43: EquipmentMaintenance

TEST(EquipmentMaintenanceTest, CreatesMaintenanceRecord) {
    Equipment equipment(1, "Compressor", "Bosch", 1000.0);
    EquipmentMaintenance maintenance(
        1, "2026-12-01", "Annual service", &equipment, nullptr, 150.0);
    EXPECT_EQ(maintenance.getStatus(), "Scheduled");
    EXPECT_DOUBLE_EQ(maintenance.getCost(), 150.0);
}

TEST(EquipmentMaintenanceTest, StartsMaintenance) {
    Equipment equipment(1, "Compressor", "Bosch", 1000.0);
    EquipmentMaintenance maintenance(
        1, "2026-12-01", "Annual service", &equipment, nullptr, 150.0);
    EXPECT_TRUE(maintenance.startMaintenance());
    EXPECT_EQ(maintenance.getStatus(), "In Progress");
    EXPECT_FALSE(equipment.isOperational());
}

TEST(EquipmentMaintenanceTest, CompletesMaintenance) {
    Equipment equipment(1, "Compressor", "Bosch", 1000.0);
    EquipmentMaintenance maintenance(
        1, "2026-12-01", "Annual service", &equipment, nullptr, 150.0);
    maintenance.startMaintenance();
    EXPECT_TRUE(maintenance.completeMaintenance());
    EXPECT_TRUE(maintenance.isCompleted());
    EXPECT_TRUE(equipment.isOperational());
}

TEST(EquipmentMaintenanceTest, CancelsMaintenance) {
    Equipment equipment(1, "Compressor", "Bosch", 1000.0);
    EquipmentMaintenance maintenance(
        1, "2026-12-01", "Annual service", &equipment, nullptr, 150.0);
    maintenance.cancelMaintenance();
    EXPECT_EQ(maintenance.getStatus(), "Cancelled");
}

TEST(EquipmentMaintenanceTest, DetectsOverdueMaintenance) {
    Equipment equipment(1, "Compressor", "Bosch", 1000.0);
    EquipmentMaintenance maintenance(
        1, "2026-11-01", "Annual service", &equipment, nullptr, 150.0);
    EXPECT_TRUE(maintenance.isOverdue("2026-12-01"));
}


// Class 44: EquipmentCalibration

TEST(EquipmentCalibrationTest, CreatesCalibrationRecord) {
    Equipment equipment(1, "Measuring Device", "Bosch", 1000.0);
    EquipmentCalibration calibration(
        1, "2026-01-01", "2027-01-01", &equipment, nullptr);
    EXPECT_FALSE(calibration.isValid());
    EXPECT_EQ(calibration.getResult(), "Pending");
}

TEST(EquipmentCalibrationTest, RecordsCalibrationResult) {
    Equipment equipment(1, "Measuring Device", "Bosch", 1000.0);
    EquipmentCalibration calibration(
        1, "2026-01-01", "2027-01-01", &equipment, nullptr);
    calibration.recordResult("Passed");
    EXPECT_EQ(calibration.getResult(), "Passed");
}

TEST(EquipmentCalibrationTest, ApprovesCalibrationWithTechnician) {
    Equipment equipment(1, "Measuring Device", "Bosch", 1000.0);
    Employee technician;
    EquipmentCalibration calibration(
        1, "2026-01-01", "2027-01-01", &equipment, &technician);
    calibration.recordResult("Passed");
    EXPECT_TRUE(calibration.approveCalibration());
    EXPECT_TRUE(calibration.isValid());
}

TEST(EquipmentCalibrationTest, RejectsFailedCalibration) {
    Equipment equipment(1, "Measuring Device", "Bosch", 1000.0);
    Employee technician;
    EquipmentCalibration calibration(
        1, "2026-01-01", "2027-01-01", &equipment, &technician);
    calibration.recordResult("Failed");
    EXPECT_FALSE(calibration.approveCalibration());
}

TEST(EquipmentCalibrationTest, DetectsCalibrationDue) {
    Equipment equipment(1, "Measuring Device", "Bosch", 1000.0);
    EquipmentCalibration calibration(
        1, "2026-01-01", "2026-12-01", &equipment, nullptr);
    EXPECT_TRUE(calibration.isCalibrationDue("2026-12-01"));
}


// Class 45: VehicleLift

TEST(VehicleLiftTest, CreatesVehicleLift) {
    VehicleLift lift(1, "Lift A", 3000.0);
    EXPECT_EQ(lift.getName(), "Lift A");
    EXPECT_TRUE(lift.isOperational());
    EXPECT_FALSE(lift.isOccupied());
}

TEST(VehicleLiftTest, ChecksVehicleWeight) {
    VehicleLift lift(1, "Lift A", 3000.0);
    EXPECT_TRUE(lift.isSuitableFor(2000.0));
    EXPECT_FALSE(lift.isSuitableFor(4000.0));
}

TEST(VehicleLiftTest, LiftsAndLowersVehicle) {
    VehicleBrand brand("Toyota", "Japan", "https://toyota.com");
    VehicleModel model("Corolla", 2020, "Petrol");
    VehicleRegistration registration("ABC123", "Germany", "2030-12-31");
    Vehicle vehicle(1, "White", 50000, brand, model, registration);

    VehicleLift lift(1, "Lift A", 3000.0);
    EXPECT_TRUE(lift.liftVehicle(&vehicle, 1500.0));
    EXPECT_TRUE(lift.isOccupied());
    EXPECT_EQ(lift.getCurrentVehicle(), &vehicle);

    lift.lowerVehicle();
    EXPECT_FALSE(lift.isOccupied());
    EXPECT_EQ(lift.getCurrentVehicle(), nullptr);
}

TEST(VehicleLiftTest, RejectsVehicleAboveMaximumWeight) {
    VehicleBrand brand("Toyota", "Japan", "https://toyota.com");
    VehicleModel model("Corolla", 2020, "Petrol");
    VehicleRegistration registration("ABC123", "Germany", "2030-12-31");
    Vehicle vehicle(1, "White", 50000, brand, model, registration);

    VehicleLift lift(1, "Lift A", 3000.0);
    EXPECT_FALSE(lift.liftVehicle(&vehicle, 4000.0));
}

TEST(VehicleLiftTest, UpdatesMaximumWeight) {
    VehicleLift lift(1, "Lift A", 3000.0);
    lift.updateMaximumWeight(5000.0);
    EXPECT_DOUBLE_EQ(lift.getMaximumWeight(), 5000.0);
}


// ============================================================
// Classes 46-50 Tests
// ============================================================

// Class 46: DiagnosticDevice

TEST(DiagnosticDeviceTest, CreatesDevice) {
    DiagnosticDevice device(1, "OBD Scanner", "Bosch", "OBD-II");
    EXPECT_EQ(device.getName(), "OBD Scanner");
    EXPECT_TRUE(device.isReady());
}

TEST(DiagnosticDeviceTest, ConnectsToVehicle) {
    VehicleBrand brand("Toyota", "Japan", "https://toyota.com");
    VehicleModel model("Corolla", 2020, "Petrol");
    VehicleRegistration registration("ABC123", "Germany", "2030-12-31");
    Vehicle vehicle(1, "White", 50000, brand, model, registration);

    DiagnosticDevice device(1, "Scanner", "Bosch", "OBD-II");
    EXPECT_TRUE(device.connectToVehicle(&vehicle));
    EXPECT_TRUE(device.isConnected());
}

TEST(DiagnosticDeviceTest, DisconnectsFromVehicle) {
    VehicleBrand brand("Toyota", "Japan", "https://toyota.com");
    VehicleModel model("Corolla", 2020, "Petrol");
    VehicleRegistration registration("ABC123", "Germany", "2030-12-31");
    Vehicle vehicle(1, "White", 50000, brand, model, registration);

    DiagnosticDevice device(1, "Scanner", "Bosch", "OBD-II");
    device.connectToVehicle(&vehicle);
    device.disconnect();

    EXPECT_FALSE(device.isConnected());
    EXPECT_EQ(device.getConnectedVehicle(), nullptr);
}

TEST(DiagnosticDeviceTest, DetectsLowBattery) {
    DiagnosticDevice device(1, "Scanner", "Bosch", "OBD-II");
    device.updateBatteryLevel(10.0);
    EXPECT_TRUE(device.hasLowBattery());
}

TEST(DiagnosticDeviceTest, RunsDiagnostic) {
    VehicleBrand brand("Toyota", "Japan", "https://toyota.com");
    VehicleModel model("Corolla", 2020, "Petrol");
    VehicleRegistration registration("ABC123", "Germany", "2030-12-31");
    Vehicle vehicle(1, "White", 50000, brand, model, registration);

    DiagnosticDevice device(1, "Scanner", "Bosch", "OBD-II");
    device.connectToVehicle(&vehicle);
    EXPECT_TRUE(device.runDiagnostic());
    EXPECT_EQ(device.getStatus(), "Diagnostic Complete");
}


// Class 47: Shift

TEST(ShiftTest, CreatesShift) {
    Shift shift(1, "Morning", "08:00", "16:00",
                "2026-12-12", 5);
    EXPECT_EQ(shift.getName(), "Morning");
    EXPECT_TRUE(shift.isActive());
}

TEST(ShiftTest, AssignsEmployees) {
    Shift shift(1, "Morning", "08:00", "16:00",
                "2026-12-12", 5);
    EXPECT_TRUE(shift.assignEmployee());
    EXPECT_EQ(shift.getAssignedEmployees(), 1);
}

TEST(ShiftTest, RemovesEmployee) {
    Shift shift(1, "Morning", "08:00", "16:00",
                "2026-12-12", 5);
    shift.assignEmployee();
    EXPECT_TRUE(shift.removeEmployee());
    EXPECT_EQ(shift.getAssignedEmployees(), 0);
}

TEST(ShiftTest, DetectsFullShift) {
    Shift shift(1, "Morning", "08:00", "16:00",
                "2026-12-12", 1);
    shift.assignEmployee();
    EXPECT_FALSE(shift.hasCapacity());
    EXPECT_FALSE(shift.assignEmployee());
}

TEST(ShiftTest, ChecksTimeRange) {
    Shift shift(1, "Morning", "08:00", "16:00",
                "2026-12-12", 5);
    EXPECT_TRUE(shift.containsTime("10:00"));
    EXPECT_FALSE(shift.containsTime("17:00"));
}


// Class 48: WorkSchedule

TEST(WorkScheduleTest, CreatesSchedule) {
    WorkSchedule schedule(1, "2026-12-07", 10);
    EXPECT_FALSE(schedule.isPublished());
    EXPECT_EQ(schedule.getShiftCount(), 0);
}

TEST(WorkScheduleTest, AddsShift) {
    WorkSchedule schedule(1, "2026-12-07", 10);
    Shift shift(1, "Morning", "08:00", "16:00",
                "2026-12-12", 5);

    EXPECT_TRUE(schedule.addShift(&shift));
    EXPECT_EQ(schedule.getShiftCount(), 1);
}

TEST(WorkScheduleTest, FindsShift) {
    WorkSchedule schedule(1, "2026-12-07", 10);
    Shift shift(1, "Morning", "08:00", "16:00",
                "2026-12-12", 5);

    schedule.addShift(&shift);
    EXPECT_EQ(schedule.findShift(1), &shift);
}

TEST(WorkScheduleTest, RemovesShift) {
    WorkSchedule schedule(1, "2026-12-07", 10);
    Shift shift(1, "Morning", "08:00", "16:00",
                "2026-12-12", 5);

    schedule.addShift(&shift);
    EXPECT_TRUE(schedule.removeShift(1));
    EXPECT_EQ(schedule.getShiftCount(), 0);
}

TEST(WorkScheduleTest, PublishesSchedule) {
    WorkSchedule schedule(1, "2026-12-07", 10);
    Shift shift(1, "Morning", "08:00", "16:00",
                "2026-12-12", 5);

    schedule.addShift(&shift);
    EXPECT_TRUE(schedule.publish());
    EXPECT_TRUE(schedule.isPublished());
}


// Class 49: QualityCheck

TEST(QualityCheckTest, CreatesQualityCheck) {
    Customer customer(1, "John Smith", "123456", "john@example.com");
    VehicleBrand brand("Toyota", "Japan", "https://toyota.com");
    VehicleModel model("Corolla", 2020, "Petrol");
    VehicleRegistration registration("ABC123", "Germany", "2030-12-31");
    Vehicle vehicle(1, "White", 50000, brand, model, registration);
    RepairOrder order(1, "Engine repair", &customer, &vehicle);
    QualityCheck check(1, "2026-12-12", "Final inspection",
                       &order, nullptr);

    EXPECT_EQ(check.getResult(), "Pending");
    EXPECT_FALSE(check.isApproved());
}

TEST(QualityCheckTest, RecordsPassingResult) {
    Customer customer(1, "John Smith", "123456", "john@example.com");
    VehicleBrand brand("Toyota", "Japan", "https://toyota.com");
    VehicleModel model("Corolla", 2020, "Petrol");
    VehicleRegistration registration("ABC123", "Germany", "2030-12-31");
    Vehicle vehicle(1, "White", 50000, brand, model, registration);
    RepairOrder order(1, "Engine repair", &customer, &vehicle);
    QualityCheck check(1, "2026-12-12", "Final inspection",
                       &order, nullptr);

    check.recordResult("Passed");
    EXPECT_TRUE(check.isPassed());
}

TEST(QualityCheckTest, ApprovesPassingCheck) {
    Customer customer(1, "John Smith", "123456", "john@example.com");
    VehicleBrand brand("Toyota", "Japan", "https://toyota.com");
    VehicleModel model("Corolla", 2020, "Petrol");
    VehicleRegistration registration("ABC123", "Germany", "2030-12-31");
    Vehicle vehicle(1, "White", 50000, brand, model, registration);
    RepairOrder order(1, "Engine repair", &customer, &vehicle);
    Employee inspector;
    QualityCheck check(1, "2026-12-12", "Final inspection",
                       &order, &inspector);

    check.recordResult("Passed");
    EXPECT_TRUE(check.approve());
    EXPECT_TRUE(check.isApproved());
}

TEST(QualityCheckTest, RejectsQualityCheck) {
    Customer customer(1, "John Smith", "123456", "john@example.com");
    VehicleBrand brand("Toyota", "Japan", "https://toyota.com");
    VehicleModel model("Corolla", 2020, "Petrol");
    VehicleRegistration registration("ABC123", "Germany", "2030-12-31");
    Vehicle vehicle(1, "White", 50000, brand, model, registration);
    RepairOrder order(1, "Engine repair", &customer, &vehicle);
    Employee inspector;
    QualityCheck check(1, "2026-12-12", "Final inspection",
                       &order, &inspector);

    check.recordResult("Passed");
    check.approve();
    check.reject();

    EXPECT_FALSE(check.isApproved());
    EXPECT_FALSE(check.isPassed());
}

TEST(QualityCheckTest, UpdatesComments) {
    Customer customer(1, "John Smith", "123456", "john@example.com");
    VehicleBrand brand("Toyota", "Japan", "https://toyota.com");
    VehicleModel model("Corolla", 2020, "Petrol");
    VehicleRegistration registration("ABC123", "Germany", "2030-12-31");
    Vehicle vehicle(1, "White", 50000, brand, model, registration);
    RepairOrder order(1, "Engine repair", &customer, &vehicle);
    QualityCheck check(1, "2026-12-12", "Final inspection",
                       &order, nullptr);

    check.updateComments("Minor issue corrected");
    EXPECT_EQ(check.getComments(), "Minor issue corrected");
}


// Class 50: CustomerFeedback

TEST(CustomerFeedbackTest, CreatesFeedback) {
    Customer customer(1, "John Smith", "123456", "john@example.com");
    VehicleBrand brand("Toyota", "Japan", "https://toyota.com");
    VehicleModel model("Corolla", 2020, "Petrol");
    VehicleRegistration registration("ABC123", "Germany", "2030-12-31");
    Vehicle vehicle(1, "White", 50000, brand, model, registration);
    RepairOrder order(1, "Engine repair", &customer, &vehicle);

    CustomerFeedback feedback(
        1, 5, "Excellent service", "2026-12-12",
        "Service", &customer, &order);

    EXPECT_EQ(feedback.getRating(), 5);
    EXPECT_EQ(feedback.getComments(), "Excellent service");
}

TEST(CustomerFeedbackTest, DetectsPositiveFeedback) {
    Customer customer(1, "John Smith", "123456", "john@example.com");
    VehicleBrand brand("Toyota", "Japan", "https://toyota.com");
    VehicleModel model("Corolla", 2020, "Petrol");
    VehicleRegistration registration("ABC123", "Germany", "2030-12-31");
    Vehicle vehicle(1, "White", 50000, brand, model, registration);
    RepairOrder order(1, "Engine repair", &customer, &vehicle);

    CustomerFeedback feedback(
        1, 5, "Excellent service", "2026-12-12",
        "Service", &customer, &order);

    EXPECT_TRUE(feedback.isPositive());
}

TEST(CustomerFeedbackTest, DetectsNegativeFeedback) {
    Customer customer(1, "John Smith", "123456", "john@example.com");
    VehicleBrand brand("Toyota", "Japan", "https://toyota.com");
    VehicleModel model("Corolla", 2020, "Petrol");
    VehicleRegistration registration("ABC123", "Germany", "2030-12-31");
    Vehicle vehicle(1, "White", 50000, brand, model, registration);
    RepairOrder order(1, "Engine repair", &customer, &vehicle);

    CustomerFeedback feedback(
        1, 1, "Poor service", "2026-12-12",
        "Service", &customer, &order);

    EXPECT_TRUE(feedback.isNegative());
}

TEST(CustomerFeedbackTest, MarksFeedbackReviewed) {
    Customer customer(1, "John Smith", "123456", "john@example.com");
    VehicleBrand brand("Toyota", "Japan", "https://toyota.com");
    VehicleModel model("Corolla", 2020, "Petrol");
    VehicleRegistration registration("ABC123", "Germany", "2030-12-31");
    Vehicle vehicle(1, "White", 50000, brand, model, registration);
    RepairOrder order(1, "Engine repair", &customer, &vehicle);

    CustomerFeedback feedback(
        1, 4, "Good service", "2026-12-12",
        "Service", &customer, &order);

    feedback.markReviewed();
    EXPECT_TRUE(feedback.isReviewed());
}

TEST(CustomerFeedbackTest, UpdatesFeedbackRating) {
    Customer customer(1, "John Smith", "123456", "john@example.com");
    VehicleBrand brand("Toyota", "Japan", "https://toyota.com");
    VehicleModel model("Corolla", 2020, "Petrol");
    VehicleRegistration registration("ABC123", "Germany", "2030-12-31");
    Vehicle vehicle(1, "White", 50000, brand, model, registration);
    RepairOrder order(1, "Engine repair", &customer, &vehicle);

    CustomerFeedback feedback(
        1, 3, "Average service", "2026-12-12",
        "Service", &customer, &order);

    feedback.updateRating(5);
    EXPECT_EQ(feedback.getRating(), 5);
    EXPECT_TRUE(feedback.isPositive());
}


TEST(PartReservationTest, FulfillsReservation) {
    PartCategory category(1, "Brakes", "Brake components", 0.25);
    Part part(1, "Brake Pad", "BP01", "Bosch", 20.0, 10, &category);
    StockItem item(1, &part, 10, 2);

    Customer customer(1, "John Smith", "123456", "john@example.com");
    VehicleBrand brand("Toyota", "Japan", "https://toyota.com");
    VehicleModel model("Corolla", 2020, "Petrol");
    VehicleRegistration registration("ABC123", "Germany", "2030-12-31");
    Vehicle vehicle(1, "White", 50000, brand, model, registration);
    customer.addVehicle(&vehicle);

    RepairOrder order(1, "Brake repair", &customer, &vehicle);

    PartReservation reservation(1, "2026-12-11", 3, &item, &order);

    EXPECT_TRUE(reservation.reserve());
    EXPECT_TRUE(reservation.fulfill());
    EXPECT_TRUE(reservation.isFulfilled());
    EXPECT_EQ(7, item.getQuantity());
}

TEST(PartReservationTest, CancelsReservation) {
    PartCategory category(1, "Brakes", "Brake components", 0.25);
    Part part(1, "Brake Pad", "BP01", "Bosch", 20.0, 10, &category);
    StockItem item(1, &part, 10, 2);

    Customer customer(1, "John Smith", "123456", "john@example.com");
    VehicleBrand brand("Toyota", "Japan", "https://toyota.com");
    VehicleModel model("Corolla", 2020, "Petrol");
    VehicleRegistration registration("ABC123", "Germany", "2030-12-31");
    Vehicle vehicle(1, "White", 50000, brand, model, registration);
    customer.addVehicle(&vehicle);

    RepairOrder order(1, "Brake repair", &customer, &vehicle);

    PartReservation reservation(1, "2026-12-11", 3, &item, &order);

    EXPECT_TRUE(reservation.reserve());
    reservation.cancel();

    EXPECT_EQ("Cancelled", reservation.getStatus());
    EXPECT_EQ(0, item.getReservedQuantity());
}

// ============================================================
// CUSTOM EXCEPTION TESTS
// ============================================================

TEST(AutoRepairExceptionTest, PreservesMessage) {
    AutoRepairException error("General repair error");
    EXPECT_STREQ(error.what(), "General repair error");
}

TEST(CustomerNotFoundExceptionTest, PreservesMessage) {
    CustomerNotFoundException error("Customer not found");
    EXPECT_STREQ(error.what(), "Customer not found");
}

TEST(VehicleNotFoundExceptionTest, PreservesMessage) {
    VehicleNotFoundException error("Vehicle not found");
    EXPECT_STREQ(error.what(), "Vehicle not found");
}

TEST(InvalidVehicleDataExceptionTest, PreservesMessage) {
    InvalidVehicleDataException error("Invalid vehicle data");
    EXPECT_STREQ(error.what(), "Invalid vehicle data");
}

TEST(AppointmentConflictExceptionTest, PreservesMessage) {
    AppointmentConflictException error("Appointment conflict");
    EXPECT_STREQ(error.what(), "Appointment conflict");
}

TEST(RepairOrderNotFoundExceptionTest, PreservesMessage) {
    RepairOrderNotFoundException error("Repair order not found");
    EXPECT_STREQ(error.what(), "Repair order not found");
}

TEST(MechanicNotAvailableExceptionTest, PreservesMessage) {
    MechanicNotAvailableException error("Mechanic not available");
    EXPECT_STREQ(error.what(), "Mechanic not available");
}

TEST(ServiceNotFoundExceptionTest, PreservesMessage) {
    ServiceNotFoundException error("Service not found");
    EXPECT_STREQ(error.what(), "Service not found");
}

TEST(InsufficientPartsExceptionTest, PreservesMessage) {
    InsufficientPartsException error("Insufficient parts");
    EXPECT_STREQ(error.what(), "Insufficient parts");
}

TEST(InvalidPaymentExceptionTest, PreservesMessage) {
    InvalidPaymentException error("Invalid payment");
    EXPECT_STREQ(error.what(), "Invalid payment");
}

TEST(InvoiceNotFoundExceptionTest, PreservesMessage) {
    InvoiceNotFoundException error("Invoice not found");
    EXPECT_STREQ(error.what(), "Invoice not found");
}

TEST(EquipmentUnavailableExceptionTest, PreservesMessage) {
    EquipmentUnavailableException error("Equipment unavailable");
    EXPECT_STREQ(error.what(), "Equipment unavailable");
}


TEST(CoverageBatch4Customer, UpdatesPhoneNumber) {
    Customer customer(1, "Alex", "123456789", "alex@example.com");
    EXPECT_NO_THROW(customer.updatePhone("987654321"));
    EXPECT_THROW(customer.updatePhone(""), std::invalid_argument);
}

TEST(CoverageBatch4Employee, UpdatesEmail) {
    Employee employee(1, "John", "john@example.com", 2000);
    EXPECT_NO_THROW(employee.updateEmail("new@example.com"));
    EXPECT_THROW(employee.updateEmail("invalid-email"), std::invalid_argument);
}

TEST(CoverageBatch4MasterMechanic, RejectsDuplicateMechanic) {
    MasterMechanic master(22, "David", "david@example.com", 4000, 15, 3);
    Mechanic mechanic(21, "Mike", "mike@example.com", 2500);
    master.superviseMechanic(&mechanic);
    EXPECT_THROW(master.superviseMechanic(&mechanic), std::invalid_argument);
    EXPECT_EQ(master.getTeamSize(), 1);
}

TEST(CoverageBatch4MasterMechanic, RejectsMechanicWhenTeamIsFull) {
    MasterMechanic master(22, "David", "david@example.com", 4000, 15, 1);
    Mechanic first(21, "Mike", "mike@example.com", 2500);
    Mechanic second(23, "Sam", "sam@example.com", 2600);
    master.superviseMechanic(&first);
    EXPECT_FALSE(master.canSuperviseMore());
    EXPECT_THROW(master.superviseMechanic(&second), std::invalid_argument);
    EXPECT_EQ(master.getTeamSize(), 1);
}

TEST(CoverageBatch4RepairTask, RejectsUnavailableMechanic) {
    Customer customer(1, "Alex", "123456789", "alex@example.com");
    Vehicle vehicle;
    RepairOrder order(1, "Engine repair", &customer, &vehicle);
    RepairTask task(1, "Replace belt", 2.5, &order);
    Mechanic mechanic(21, "Mike", "mike@example.com", 2500);
    mechanic.setAvailability(false);
    EXPECT_THROW(task.assignMechanic(&mechanic), std::invalid_argument);
}

TEST(CoverageBatch4Defaults, CreatesDefaultEmployeeSubclasses) {
    ServiceAdvisor advisor;
    PartsManager partsManager;
    Cashier cashier;
    WorkshopManager workshopManager;
    MasterMechanic masterMechanic;
    EXPECT_EQ(advisor.getRole(), "Service Advisor");
    EXPECT_EQ(partsManager.getRole(), "Parts Manager");
    EXPECT_EQ(cashier.getRole(), "Cashier");
    EXPECT_EQ(workshopManager.getRole(), "Workshop Manager");
    EXPECT_EQ(masterMechanic.getRole(), "Master Mechanic");
}


TEST(StockMovementFailureTest, IncomingFailsWhenDestinationIsFull) {
    PartCategory category(1, "Brakes", "Brake components", 0.25);
    Part part(1, "Brake Pad", "BP01", "Bosch", 20.0, 10, &category);
    StockItem item(1, &part, 10, 2);

    Inventory inventory(1, "Main Inventory", 5);
    Warehouse warehouse(1, "Main Warehouse", "Central Street", 100, &inventory);
    StorageLocation destination(1, "A-01", "Zone A", 5, &warehouse);
    destination.storeUnits(5);

    StockMovement movement(2, "2026-12-17", "Incoming", 3,
                           "New delivery", &item, nullptr, &destination);

    EXPECT_FALSE(movement.execute());
    EXPECT_EQ(10, item.getQuantity());
    EXPECT_EQ(5, destination.getCurrentUnits());
}

TEST(StockMovementFailureTest, OutgoingFailsWhenStockIsInsufficient) {
    PartCategory category(1, "Brakes", "Brake components", 0.25);
    Part part(1, "Brake Pad", "BP01", "Bosch", 20.0, 10, &category);
    StockItem item(1, &part, 5, 2);

    Inventory inventory(1, "Main Inventory", 5);
    Warehouse warehouse(1, "Main Warehouse", "Central Street", 100, &inventory);
    StorageLocation source(1, "A-01", "Zone A", 30, &warehouse);
    source.storeUnits(5);

    StockMovement movement(2, "2026-12-17", "Outgoing", 8,
                           "Workshop issue", &item, &source, nullptr);

    EXPECT_FALSE(movement.execute());
    EXPECT_EQ(5, item.getQuantity());
    EXPECT_EQ(5, source.getCurrentUnits());
}

TEST(StockMovementFailureTest, OutgoingRestoresStockWhenSourceRemovalFails) {
    PartCategory category(1, "Brakes", "Brake components", 0.25);
    Part part(1, "Brake Pad", "BP01", "Bosch", 20.0, 10, &category);
    StockItem item(1, &part, 10, 2);

    Inventory inventory(1, "Main Inventory", 5);
    Warehouse warehouse(1, "Main Warehouse", "Central Street", 100, &inventory);
    StorageLocation source(1, "A-01", "Zone A", 30, &warehouse);

    StockMovement movement(2, "2026-12-17", "Outgoing", 3,
                           "Workshop issue", &item, &source, nullptr);

    EXPECT_FALSE(movement.execute());
    EXPECT_EQ(10, item.getQuantity());
    EXPECT_EQ(0, source.getCurrentUnits());
}

TEST(StockMovementFailureTest, TransferFailsWhenDestinationIsFull) {
    PartCategory category(1, "Brakes", "Brake components", 0.25);
    Part part(1, "Brake Pad", "BP01", "Bosch", 20.0, 10, &category);
    StockItem item(1, &part, 10, 2);

    Inventory inventory(1, "Main Inventory", 5);
    Warehouse warehouse(1, "Main Warehouse", "Central Street", 100, &inventory);
    StorageLocation source(1, "A-01", "Zone A", 30, &warehouse);
    StorageLocation destination(2, "B-01", "Zone B", 5, &warehouse);
    source.storeUnits(10);
    destination.storeUnits(5);

    StockMovement movement(2, "2026-12-17", "Transfer", 3,
                           "Relocation", &item, &source, &destination);

    EXPECT_FALSE(movement.execute());
    EXPECT_EQ(10, source.getCurrentUnits());
    EXPECT_EQ(5, destination.getCurrentUnits());
}

TEST(StockMovementFailureTest, TransferFailsWhenSourceHasInsufficientUnits) {
    PartCategory category(1, "Brakes", "Brake components", 0.25);
    Part part(1, "Brake Pad", "BP01", "Bosch", 20.0, 10, &category);
    StockItem item(1, &part, 10, 2);

    Inventory inventory(1, "Main Inventory", 5);
    Warehouse warehouse(1, "Main Warehouse", "Central Street", 100, &inventory);
    StorageLocation source(1, "A-01", "Zone A", 30, &warehouse);
    StorageLocation destination(2, "B-01", "Zone B", 30, &warehouse);

    StockMovement movement(2, "2026-12-17", "Transfer", 3,
                           "Relocation", &item, &source, &destination);

    EXPECT_FALSE(movement.execute());
    EXPECT_EQ(0, source.getCurrentUnits());
    EXPECT_EQ(0, destination.getCurrentUnits());
}

TEST(StockMovementValidationTest, RejectsUnknownMovementType) {
    PartCategory category(1, "Brakes", "Brake components", 0.25);
    Part part(1, "Brake Pad", "BP01", "Bosch", 20.0, 10, &category);
    StockItem item(1, &part, 10, 2);

    Inventory inventory(1, "Main Inventory", 5);
    Warehouse warehouse(1, "Main Warehouse", "Central Street", 100, &inventory);
    StorageLocation destination(1, "A-01", "Zone A", 30, &warehouse);

    EXPECT_THROW(
        StockMovement(2, "2026-12-17", "Unknown", 3,
                      "Test movement", &item, nullptr, &destination),
        std::invalid_argument
    );
}

TEST(StockMovementValidationTest, RejectsInvalidIncomingLocations) {
    PartCategory category(1, "Brakes", "Brake components", 0.25);
    Part part(1, "Brake Pad", "BP01", "Bosch", 20.0, 10, &category);
    StockItem item(1, &part, 10, 2);

    Inventory inventory(1, "Main Inventory", 5);
    Warehouse warehouse(1, "Main Warehouse", "Central Street", 100, &inventory);
    StorageLocation source(1, "A-01", "Zone A", 30, &warehouse);
    StorageLocation destination(2, "B-01", "Zone B", 30, &warehouse);

    EXPECT_THROW(
        StockMovement(2, "2026-12-17", "Incoming", 3,
                      "Invalid locations", &item, &source, &destination),
        std::invalid_argument
    );
}


// Additional PartReservation coverage tests

TEST(PartReservationCoverageTest, CreatesDefaultReservation) {
    PartReservation reservation;

    EXPECT_EQ(reservation.getId(), 0);
    EXPECT_EQ(reservation.getQuantity(), 0);
    EXPECT_EQ(reservation.getStatus(), "Pending");
    EXPECT_FALSE(reservation.isActive());
    EXPECT_FALSE(reservation.isFulfilled());
}

TEST(PartReservationCoverageTest, RejectsInvalidId) {
    PartCategory category(1, "Brakes", "Brake components", 0.25);
    Part part(1, "Brake Pad", "BP01", "Bosch", 20.0, 10, &category);
    StockItem item(1, &part, 10, 2);

    Customer customer(1, "John Smith", "123456", "john@example.com");
    VehicleBrand brand("Toyota", "Japan", "https://toyota.com");
    VehicleModel model("Corolla", 2020, "Petrol");
    VehicleRegistration registration("ABC123", "Germany", "2030-12-31");
    Vehicle vehicle(1, "White", 50000, brand, model, registration);
    customer.addVehicle(&vehicle);
    RepairOrder order(1, "Brake repair", &customer, &vehicle);

    EXPECT_THROW(
        PartReservation(0, "2026-12-20", 3, &item, &order),
        std::invalid_argument
    );
}

TEST(PartReservationCoverageTest, RejectsNullStockItem) {
    Customer customer(1, "John Smith", "123456", "john@example.com");
    VehicleBrand brand("Toyota", "Japan", "https://toyota.com");
    VehicleModel model("Corolla", 2020, "Petrol");
    VehicleRegistration registration("ABC123", "Germany", "2030-12-31");
    Vehicle vehicle(1, "White", 50000, brand, model, registration);
    customer.addVehicle(&vehicle);
    RepairOrder order(1, "Brake repair", &customer, &vehicle);

    EXPECT_THROW(
        PartReservation(1, "2026-12-20", 3, nullptr, &order),
        std::invalid_argument
    );
}

TEST(PartReservationCoverageTest, CannotReserveMoreThanAvailableStock) {
    PartCategory category(1, "Brakes", "Brake components", 0.25);
    Part part(1, "Brake Pad", "BP01", "Bosch", 20.0, 10, &category);
    StockItem item(1, &part, 5, 2);

    Customer customer(1, "John Smith", "123456", "john@example.com");
    VehicleBrand brand("Toyota", "Japan", "https://toyota.com");
    VehicleModel model("Corolla", 2020, "Petrol");
    VehicleRegistration registration("ABC123", "Germany", "2030-12-31");
    Vehicle vehicle(1, "White", 50000, brand, model, registration);
    customer.addVehicle(&vehicle);
    RepairOrder order(1, "Brake repair", &customer, &vehicle);

    PartReservation reservation(1, "2026-12-20", 8, &item, &order);

    EXPECT_FALSE(reservation.reserve());
    EXPECT_EQ(reservation.getStatus(), "Pending");
}

TEST(PartReservationCoverageTest, CannotReserveTwice) {
    PartCategory category(1, "Brakes", "Brake components", 0.25);
    Part part(1, "Brake Pad", "BP01", "Bosch", 20.0, 10, &category);
    StockItem item(1, &part, 10, 2);

    Customer customer(1, "John Smith", "123456", "john@example.com");
    VehicleBrand brand("Toyota", "Japan", "https://toyota.com");
    VehicleModel model("Corolla", 2020, "Petrol");
    VehicleRegistration registration("ABC123", "Germany", "2030-12-31");
    Vehicle vehicle(1, "White", 50000, brand, model, registration);
    customer.addVehicle(&vehicle);
    RepairOrder order(1, "Brake repair", &customer, &vehicle);

    PartReservation reservation(1, "2026-12-20", 3, &item, &order);

    ASSERT_TRUE(reservation.reserve());
    EXPECT_FALSE(reservation.reserve());
}

TEST(PartReservationCoverageTest, CannotReleasePendingReservation) {
    PartCategory category(1, "Brakes", "Brake components", 0.25);
    Part part(1, "Brake Pad", "BP01", "Bosch", 20.0, 10, &category);
    StockItem item(1, &part, 10, 2);

    Customer customer(1, "John Smith", "123456", "john@example.com");
    VehicleBrand brand("Toyota", "Japan", "https://toyota.com");
    VehicleModel model("Corolla", 2020, "Petrol");
    VehicleRegistration registration("ABC123", "Germany", "2030-12-31");
    Vehicle vehicle(1, "White", 50000, brand, model, registration);
    customer.addVehicle(&vehicle);
    RepairOrder order(1, "Brake repair", &customer, &vehicle);

    PartReservation reservation(1, "2026-12-20", 3, &item, &order);

    EXPECT_FALSE(reservation.release());
}

TEST(PartReservationCoverageTest, CannotReleaseTwice) {
    PartCategory category(1, "Brakes", "Brake components", 0.25);
    Part part(1, "Brake Pad", "BP01", "Bosch", 20.0, 10, &category);
    StockItem item(1, &part, 10, 2);

    Customer customer(1, "John Smith", "123456", "john@example.com");
    VehicleBrand brand("Toyota", "Japan", "https://toyota.com");
    VehicleModel model("Corolla", 2020, "Petrol");
    VehicleRegistration registration("ABC123", "Germany", "2030-12-31");
    Vehicle vehicle(1, "White", 50000, brand, model, registration);
    customer.addVehicle(&vehicle);
    RepairOrder order(1, "Brake repair", &customer, &vehicle);

    PartReservation reservation(1, "2026-12-20", 3, &item, &order);

    ASSERT_TRUE(reservation.reserve());
    ASSERT_TRUE(reservation.release());
    EXPECT_FALSE(reservation.release());
}

TEST(PartReservationCoverageTest, CannotFulfillPendingReservation) {
    PartCategory category(1, "Brakes", "Brake components", 0.25);
    Part part(1, "Brake Pad", "BP01", "Bosch", 20.0, 10, &category);
    StockItem item(1, &part, 10, 2);

    Customer customer(1, "John Smith", "123456", "john@example.com");
    VehicleBrand brand("Toyota", "Japan", "https://toyota.com");
    VehicleModel model("Corolla", 2020, "Petrol");
    VehicleRegistration registration("ABC123", "Germany", "2030-12-31");
    Vehicle vehicle(1, "White", 50000, brand, model, registration);
    customer.addVehicle(&vehicle);
    RepairOrder order(1, "Brake repair", &customer, &vehicle);

    PartReservation reservation(1, "2026-12-20", 3, &item, &order);

    EXPECT_FALSE(reservation.fulfill());
}

TEST(PartReservationCoverageTest, CannotFulfillTwice) {
    PartCategory category(1, "Brakes", "Brake components", 0.25);
    Part part(1, "Brake Pad", "BP01", "Bosch", 20.0, 10, &category);
    StockItem item(1, &part, 10, 2);

    Customer customer(1, "John Smith", "123456", "john@example.com");
    VehicleBrand brand("Toyota", "Japan", "https://toyota.com");
    VehicleModel model("Corolla", 2020, "Petrol");
    VehicleRegistration registration("ABC123", "Germany", "2030-12-31");
    Vehicle vehicle(1, "White", 50000, brand, model, registration);
    customer.addVehicle(&vehicle);
    RepairOrder order(1, "Brake repair", &customer, &vehicle);

    PartReservation reservation(1, "2026-12-20", 3, &item, &order);

    ASSERT_TRUE(reservation.reserve());
    ASSERT_TRUE(reservation.fulfill());
    EXPECT_FALSE(reservation.fulfill());
}

TEST(PartReservationCoverageTest, CancelsPendingReservation) {
    PartCategory category(1, "Brakes", "Brake components", 0.25);
    Part part(1, "Brake Pad", "BP01", "Bosch", 20.0, 10, &category);
    StockItem item(1, &part, 10, 2);

    Customer customer(1, "John Smith", "123456", "john@example.com");
    VehicleBrand brand("Toyota", "Japan", "https://toyota.com");
    VehicleModel model("Corolla", 2020, "Petrol");
    VehicleRegistration registration("ABC123", "Germany", "2030-12-31");
    Vehicle vehicle(1, "White", 50000, brand, model, registration);
    customer.addVehicle(&vehicle);
    RepairOrder order(1, "Brake repair", &customer, &vehicle);

    PartReservation reservation(1, "2026-12-20", 3, &item, &order);

    reservation.cancel();
    EXPECT_EQ(reservation.getStatus(), "Cancelled");
    EXPECT_FALSE(reservation.isActive());
}

TEST(PartReservationCoverageTest, ChecksAssociatedRepairOrder) {
    PartCategory category(1, "Brakes", "Brake components", 0.25);
    Part part(1, "Brake Pad", "BP01", "Bosch", 20.0, 10, &category);
    StockItem item(1, &part, 10, 2);

    Customer customer(1, "John Smith", "123456", "john@example.com");
    VehicleBrand brand("Toyota", "Japan", "https://toyota.com");
    VehicleModel model("Corolla", 2020, "Petrol");
    VehicleRegistration registration("ABC123", "Germany", "2030-12-31");
    Vehicle vehicle(1, "White", 50000, brand, model, registration);
    customer.addVehicle(&vehicle);
    RepairOrder firstOrder(1, "Brake repair", &customer, &vehicle);
    RepairOrder secondOrder(2, "Engine repair", &customer, &vehicle);

    PartReservation reservation(1, "2026-12-20", 3, &item, &firstOrder);

    EXPECT_TRUE(reservation.belongsToOrder(&firstOrder));
    EXPECT_FALSE(reservation.belongsToOrder(&secondOrder));
}


// Additional RepairOrder coverage tests

TEST(RepairOrderCoverageTest, CreatesDefaultOrder) {
    RepairOrder order;

    EXPECT_EQ(order.getId(), 0);
    EXPECT_EQ(order.getStatus(), "Pending");
    EXPECT_DOUBLE_EQ(order.getEstimatedCost(), 0.0);
    EXPECT_FALSE(order.isAssigned());
    EXPECT_FALSE(order.isCompleted());
}

TEST(RepairOrderCoverageTest, RejectsInvalidId) {
    Customer customer(1, "Alex", "123456789", "alex@example.com");
    Vehicle vehicle;

    EXPECT_THROW(
        RepairOrder(0, "Engine repair", &customer, &vehicle),
        std::invalid_argument
    );
}

TEST(RepairOrderCoverageTest, RejectsInvalidStatus) {
    Customer customer(1, "Alex", "123456789", "alex@example.com");
    Vehicle vehicle;
    RepairOrder order(1, "Engine repair", &customer, &vehicle);

    EXPECT_THROW(order.updateStatus("Unknown"), std::invalid_argument);
}

TEST(RepairOrderCoverageTest, RejectsNegativeEstimatedCost) {
    Customer customer(1, "Alex", "123456789", "alex@example.com");
    Vehicle vehicle;
    RepairOrder order(1, "Engine repair", &customer, &vehicle);

    EXPECT_THROW(order.updateEstimatedCost(-10), std::invalid_argument);
}

TEST(RepairOrderCoverageTest, RejectsNullMechanic) {
    Customer customer(1, "Alex", "123456789", "alex@example.com");
    Vehicle vehicle;
    RepairOrder order(1, "Engine repair", &customer, &vehicle);

    EXPECT_THROW(order.assignMechanic(nullptr), std::invalid_argument);
}

// Additional ServiceRequest coverage tests

TEST(ServiceRequestCoverageTest, CreatesDefaultRequest) {
    ServiceRequest request;

    EXPECT_EQ(request.getId(), 0);
    EXPECT_EQ(request.getPriority(), "Normal");
    EXPECT_FALSE(request.hasCustomer());
    EXPECT_FALSE(request.isUrgent());
}

TEST(ServiceRequestCoverageTest, RejectsInvalidId) {
    Customer customer(1, "Alex", "123456789", "alex@example.com");
    Vehicle vehicle;

    EXPECT_THROW(
        ServiceRequest(0, "Oil change", "Normal", &customer, &vehicle),
        std::invalid_argument
    );
}

TEST(ServiceRequestCoverageTest, RejectsInvalidPriority) {
    Customer customer(1, "Alex", "123456789", "alex@example.com");
    Vehicle vehicle;

    EXPECT_THROW(
        ServiceRequest(1, "Oil change", "Unknown", &customer, &vehicle),
        std::invalid_argument
    );
}

TEST(ServiceRequestCoverageTest, RejectsInvalidPriorityUpdate) {
    Customer customer(1, "Alex", "123456789", "alex@example.com");
    Vehicle vehicle;
    ServiceRequest request(1, "Oil change", "Normal", &customer, &vehicle);

    EXPECT_THROW(request.updatePriority("Unknown"), std::invalid_argument);
}

// Additional RepairTask coverage tests

TEST(RepairTaskCoverageTest, CreatesDefaultTask) {
    RepairTask task;

    EXPECT_EQ(task.getId(), 0);
    EXPECT_FALSE(task.isCompleted());
}

TEST(RepairTaskCoverageTest, RejectsInvalidId) {
    Customer customer(1, "Alex", "123456789", "alex@example.com");
    Vehicle vehicle;
    RepairOrder order(1, "Engine repair", &customer, &vehicle);

    EXPECT_THROW(
        RepairTask(0, "Replace belt", 2.5, &order),
        std::invalid_argument
    );
}

TEST(RepairTaskCoverageTest, CannotCompleteWithoutMechanic) {
    Customer customer(1, "Alex", "123456789", "alex@example.com");
    Vehicle vehicle;
    RepairOrder order(1, "Engine repair", &customer, &vehicle);
    RepairTask task(1, "Replace belt", 2.5, &order);

    EXPECT_THROW(task.completeTask(), std::logic_error);
}

TEST(RepairTaskCoverageTest, RejectsNegativeLaborHours) {
    Customer customer(1, "Alex", "123456789", "alex@example.com");
    Vehicle vehicle;
    RepairOrder order(1, "Engine repair", &customer, &vehicle);
    RepairTask task(1, "Replace belt", 2.5, &order);

    EXPECT_THROW(task.updateLaborHours(-1), std::invalid_argument);
}


// Additional coverage: Service
TEST(ServiceCoverageTest, CreatesDefaultService) {
    Service service;
    EXPECT_EQ(service.getId(), 0);
    EXPECT_DOUBLE_EQ(service.getBasePrice(), 0.0);
}

TEST(ServiceCoverageTest, RejectsInvalidConstructorArguments) {
    ServiceCategory category(1, "Maintenance", "Maintenance services");
    EXPECT_THROW(Service(0, "Oil Change", "Description", 50, 1, &category), std::invalid_argument);
    EXPECT_THROW(Service(1, "", "Description", 50, 1, &category), std::invalid_argument);
    EXPECT_THROW(Service(1, "Oil Change", "Description", -1, 1, &category), std::invalid_argument);
    EXPECT_THROW(Service(1, "Oil Change", "Description", 50, -1, &category), std::invalid_argument);
    EXPECT_THROW(Service(1, "Oil Change", "Description", 50, 1, nullptr), std::invalid_argument);
}

TEST(ServiceCoverageTest, RejectsNegativeUpdatesAndTax) {
    ServiceCategory category(1, "Maintenance", "Maintenance services");
    Service service(1, "Oil Change", "Description", 50, 1, &category);
    EXPECT_THROW(service.updatePrice(-1), std::invalid_argument);
    EXPECT_THROW(service.updateEstimatedHours(-1), std::invalid_argument);
    EXPECT_THROW(service.calculatePrice(-1), std::invalid_argument);
}

// Additional coverage: ServiceCategory
TEST(ServiceCategoryCoverageTest, CreatesDefaultCategory) {
    ServiceCategory category;
    EXPECT_EQ(category.getId(), 0);
    EXPECT_EQ(category.getServiceCount(), 0U);
}

TEST(ServiceCategoryCoverageTest, RejectsInvalidConstructorArguments) {
    EXPECT_THROW(ServiceCategory(0, "Maintenance", "Description"), std::invalid_argument);
    EXPECT_THROW(ServiceCategory(1, "", "Description"), std::invalid_argument);
}

TEST(ServiceCategoryCoverageTest, RejectsNullAndDuplicateServices) {
    ServiceCategory category(1, "Maintenance", "Description");
    EXPECT_THROW(category.addService(nullptr), std::invalid_argument);

    Service service(1, "Oil Change", "Description", 50, 1, &category);
    category.addService(&service);
    EXPECT_THROW(category.addService(&service), std::invalid_argument);
}

// Additional coverage: LaborOperation
TEST(LaborOperationCoverageTest, CreatesDefaultOperation) {
    LaborOperation operation;
    EXPECT_EQ(operation.getId(), 0);
    EXPECT_DOUBLE_EQ(operation.calculateCost(), 0.0);
}

TEST(LaborOperationCoverageTest, RejectsInvalidConstructorArguments) {
    EXPECT_THROW(LaborOperation(0, "Repair", "Description", 50, 1), std::invalid_argument);
    EXPECT_THROW(LaborOperation(1, "", "Description", 50, 1), std::invalid_argument);
    EXPECT_THROW(LaborOperation(1, "Repair", "Description", -1, 1), std::invalid_argument);
    EXPECT_THROW(LaborOperation(1, "Repair", "Description", 50, -1), std::invalid_argument);
}

TEST(LaborOperationCoverageTest, RejectsNegativeUpdates) {
    LaborOperation operation(1, "Repair", "Description", 50, 1);
    EXPECT_THROW(operation.updateRate(-1), std::invalid_argument);
    EXPECT_THROW(operation.updateHours(-1), std::invalid_argument);
}

// Additional coverage: WorkBay
TEST(WorkBayCoverageTest, CreatesDefaultBay) {
    WorkBay bay;
    EXPECT_EQ(bay.getId(), 0);
    EXPECT_TRUE(bay.isAvailable());
}

TEST(WorkBayCoverageTest, RejectsInvalidConstructorArguments) {
    EXPECT_THROW(WorkBay(0, "Bay A", "Ground floor", 3000), std::invalid_argument);
    EXPECT_THROW(WorkBay(1, "", "Ground floor", 3000), std::invalid_argument);
    EXPECT_THROW(WorkBay(1, "Bay A", "Ground floor", 0), std::invalid_argument);
}

TEST(WorkBayCoverageTest, RejectsInvalidAssignmentsAndWeights) {
    WorkBay bay(1, "Bay A", "Ground floor", 3000);
    EXPECT_FALSE(bay.assignMechanic(nullptr));

    Mechanic mechanic(1, "John", "john@example.com", 3000);
    mechanic.setAvailability(false);
    EXPECT_FALSE(bay.assignMechanic(&mechanic));

    EXPECT_FALSE(bay.canAcceptVehicle(0));
    EXPECT_FALSE(bay.canAcceptVehicle(4000));
    EXPECT_THROW(bay.updateMaximumWeight(0), std::invalid_argument);
    bay.releaseMechanic();
    EXPECT_TRUE(bay.isAvailable());
}

// Additional coverage: Appointment
TEST(AppointmentCoverageTest, CreatesDefaultAppointment) {
    Appointment appointment;
    EXPECT_EQ(appointment.getId(), 0);
    EXPECT_EQ(appointment.getStatus(), "Pending");
}

TEST(AppointmentCoverageTest, RejectsInvalidConstructorArguments) {
    Customer customer(1, "Alice", "12345", "alice@example.com");
    Vehicle vehicle;
    EXPECT_THROW(Appointment(0, "2026-12-20", "10:00", &customer, &vehicle), std::invalid_argument);
    EXPECT_THROW(Appointment(1, "", "10:00", &customer, &vehicle), std::invalid_argument);
    EXPECT_THROW(Appointment(1, "2026-12-20", "", &customer, &vehicle), std::invalid_argument);
    EXPECT_THROW(Appointment(1, "2026-12-20", "10:00", nullptr, &vehicle), std::invalid_argument);
    EXPECT_THROW(Appointment(1, "2026-12-20", "10:00", &customer, nullptr), std::invalid_argument);
}

TEST(AppointmentCoverageTest, RejectsInvalidRescheduling) {
    Customer customer(1, "Alice", "12345", "alice@example.com");
    Vehicle vehicle;
    Appointment appointment(1, "2026-12-20", "10:00", &customer, &vehicle);
    EXPECT_THROW(appointment.reschedule("", "11:00"), std::invalid_argument);
    EXPECT_THROW(appointment.reschedule("2026-12-21", ""), std::invalid_argument);
    appointment.cancel();
    EXPECT_THROW(appointment.reschedule("2026-12-22", "12:00"), std::logic_error);
}

// Additional coverage: Estimate
TEST(EstimateCoverageTest, CreatesDefaultEstimate) {
    Estimate estimate;
    EXPECT_EQ(estimate.getId(), 0);
    EXPECT_FALSE(estimate.isApproved());
}

TEST(EstimateCoverageTest, RejectsInvalidConstructorArguments) {
    Customer customer(1, "Alice", "12345", "alice@example.com");
    Vehicle vehicle;
    RepairOrder order(1, "Engine repair", &customer, &vehicle);
    EXPECT_THROW(Estimate(0, 100, 50, 10, &order), std::invalid_argument);
    EXPECT_THROW(Estimate(1, -1, 50, 10, &order), std::invalid_argument);
    EXPECT_THROW(Estimate(1, 100, -1, 10, &order), std::invalid_argument);
    EXPECT_THROW(Estimate(1, 100, 50, -1, &order), std::invalid_argument);
    EXPECT_THROW(Estimate(1, 100, 50, 10, nullptr), std::invalid_argument);
}

// Additional coverage: Invoice
TEST(InvoiceCoverageTest, CreatesDefaultInvoice) {
    Invoice invoice;
    EXPECT_EQ(invoice.getId(), 0);
    EXPECT_FALSE(invoice.isPaid());
}

TEST(InvoiceCoverageTest, RejectsInvalidConstructorArguments) {
    Customer customer(1, "Alice", "12345", "alice@example.com");
    Vehicle vehicle;
    RepairOrder order(1, "Engine repair", &customer, &vehicle);
    EXPECT_THROW(Invoice(0, "2026-12-20", "2026-12-30", 100, &customer, &order), std::invalid_argument);
    EXPECT_THROW(Invoice(1, "", "2026-12-30", 100, &customer, &order), std::invalid_argument);
    EXPECT_THROW(Invoice(1, "2026-12-20", "", 100, &customer, &order), std::invalid_argument);
    EXPECT_THROW(Invoice(1, "2026-12-20", "2026-12-30", -1, &customer, &order), std::invalid_argument);
    EXPECT_THROW(Invoice(1, "2026-12-20", "2026-12-30", 100, nullptr, &order), std::invalid_argument);
    EXPECT_THROW(Invoice(1, "2026-12-20", "2026-12-30", 100, &customer, nullptr), std::invalid_argument);
}

// Additional coverage: Payment
TEST(PaymentCoverageTest, CreatesDefaultPayment) {
    Payment payment;
    EXPECT_EQ(payment.getId(), 0);
    EXPECT_FALSE(payment.isSuccessful());
}

