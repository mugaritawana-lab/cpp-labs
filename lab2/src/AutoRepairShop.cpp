
#include "AutoRepairShop.h"

#include <stdexcept>
#include <algorithm>
#include <cctype>

// ===============================
// 1. CustomerProfile
// ===============================

CustomerProfile::CustomerProfile()
    : preferredContact("Email"),
      notes(""),
      loyaltyPoints(0) {}

CustomerProfile::CustomerProfile(
    const std::string& contact,
    const std::string& notes,
    int points)
    : preferredContact(contact),
      notes(notes),
      loyaltyPoints(points) {

    if (points < 0) {
        throw std::invalid_argument("Loyalty points cannot be negative.");
    }
}

void CustomerProfile::addLoyaltyPoints(int points) {
    if (points <= 0) {
        throw std::invalid_argument("Points must be positive.");
    }

    loyaltyPoints += points;
}

void CustomerProfile::updateContact(const std::string& contact) {
    if (contact.empty()) {
        throw std::invalid_argument("Contact method cannot be empty.");
    }

    preferredContact = contact;
}

void CustomerProfile::updateNotes(const std::string& newNotes) {
    notes = newNotes;
}

bool CustomerProfile::isPreferredCustomer() const {
    return loyaltyPoints >= 100;
}

int CustomerProfile::getLoyaltyPoints() const {
    return loyaltyPoints;
}

// ===============================
// 2. VehicleBrand
// ===============================

VehicleBrand::VehicleBrand()
    : name("Unknown"),
      country("Unknown"),
      website("") {}

VehicleBrand::VehicleBrand(
    const std::string& name,
    const std::string& country,
    const std::string& website)
    : name(name),
      country(country),
      website(website) {

    if (name.empty()) {
        throw std::invalid_argument("Brand name cannot be empty.");
    }
}

void VehicleBrand::updateWebsite(const std::string& newWebsite) {
    website = newWebsite;
}

bool VehicleBrand::matches(const std::string& brandName) const {
    return name == brandName;
}

std::string VehicleBrand::getName() const {
    return name;
}

// ===============================
// 3. VehicleModel
// ===============================

VehicleModel::VehicleModel()
    : name("Unknown"),
      productionYear(2000),
      engineType("Unknown") {}

VehicleModel::VehicleModel(
    const std::string& name,
    int year,
    const std::string& engine)
    : name(name),
      productionYear(year),
      engineType(engine) {

    if (name.empty()) {
        throw std::invalid_argument("Model name cannot be empty.");
    }

    if (!isYearValid()) {
        throw std::invalid_argument("Invalid production year.");
    }
}

void VehicleModel::updateEngineType(const std::string& engine) {
    if (engine.empty()) {
        throw std::invalid_argument("Engine type cannot be empty.");
    }

    engineType = engine;
}

bool VehicleModel::isYearValid() const {
    return productionYear >= 1886 && productionYear <= 2100;
}

std::string VehicleModel::getName() const {
    return name;
}

// ===============================
// 4. VehicleRegistration
// ===============================

VehicleRegistration::VehicleRegistration()
    : registrationNumber(""),
      country(""),
      expiryDate("") {}

VehicleRegistration::VehicleRegistration(
    const std::string& number,
    const std::string& country,
    const std::string& expiry)
    : registrationNumber(number),
      country(country),
      expiryDate(expiry) {

    if (number.empty()) {
        throw std::invalid_argument(
            "Registration number cannot be empty.");
    }
}

void VehicleRegistration::updateExpiryDate(
    const std::string& expiry) {

    if (expiry.empty()) {
        throw std::invalid_argument("Expiry date cannot be empty.");
    }

    expiryDate = expiry;
}

bool VehicleRegistration::hasRegistrationNumber() const {
    return !registrationNumber.empty();
}

std::string VehicleRegistration::getRegistrationNumber() const {
    return registrationNumber;
}

// ===============================
// 5. Vehicle
// ===============================

Vehicle::Vehicle()
    : id(0),
      colour("Unknown"),
      mileage(0),
      owner(nullptr),
      brand(),
      model(),
      registration() {}

Vehicle::Vehicle(
    int id,
    const std::string& colour,
    int mileage,
    const VehicleBrand& brand,
    const VehicleModel& model,
    const VehicleRegistration& registration)
    : id(id),
      colour(colour),
      mileage(mileage),
      owner(nullptr),
      brand(brand),
      model(model),
      registration(registration) {

    if (id <= 0) {
        throw std::invalid_argument("Vehicle ID must be positive.");
    }

    if (colour.empty()) {
        throw std::invalid_argument("Vehicle colour cannot be empty.");
    }

    if (mileage < 0) {
        throw std::invalid_argument("Mileage cannot be negative.");
    }
}

void Vehicle::updateMileage(int newMileage) {
    if (newMileage < mileage) {
        throw std::invalid_argument(
            "New mileage cannot be lower than current mileage.");
    }

    mileage = newMileage;
}

void Vehicle::changeColour(const std::string& newColour) {
    if (newColour.empty()) {
        throw std::invalid_argument("Colour cannot be empty.");
    }

    colour = newColour;
}

bool Vehicle::needsInspection() const {
    return mileage >= 10000 && mileage % 10000 < 1000;
}

void Vehicle::assignOwner(Customer* customer) {
    owner = customer;
}

int Vehicle::getId() const {
    return id;
}

int Vehicle::getMileage() const {
    return mileage;
}

std::string Vehicle::getColour() const {
    return colour;
}

Customer* Vehicle::getOwner() const {
    return owner;
}

// ===============================
// 6. Customer
// ===============================

Customer::Customer()
    : id(0),
      name("Unknown"),
      phone(""),
      email(""),
      profile(),
      vehicles() {}

Customer::Customer(
    int id,
    const std::string& name,
    const std::string& phone,
    const std::string& email)
    : id(id),
      name(name),
      phone(phone),
      email(email),
      profile(),
      vehicles() {

    if (id <= 0) {
        throw std::invalid_argument("Customer ID must be positive.");
    }

    if (name.empty()) {
        throw std::invalid_argument("Customer name cannot be empty.");
    }

    if (phone.empty()) {
        throw std::invalid_argument("Phone cannot be empty.");
    }

    if (email.empty() || email.find('@') == std::string::npos) {
        throw std::invalid_argument("Invalid email address.");
    }
}

void Customer::updatePhone(const std::string& newPhone) {
    if (newPhone.empty()) {
        throw std::invalid_argument("Phone cannot be empty.");
    }

    phone = newPhone;
}

void Customer::updateEmail(const std::string& newEmail) {
    if (newEmail.empty() ||
        newEmail.find('@') == std::string::npos) {
        throw std::invalid_argument("Invalid email address.");
    }

    email = newEmail;
}

void Customer::addVehicle(Vehicle* vehicle) {
    if (vehicle == nullptr) {
        throw std::invalid_argument("Vehicle cannot be null.");
    }

    if (ownsVehicle(vehicle->getId())) {
        throw std::invalid_argument(
            "Customer already owns this vehicle.");
    }

    vehicles.push_back(vehicle);
    vehicle->assignOwner(this);
}

void Customer::removeVehicle(int vehicleId) {
    auto it = std::find_if(
        vehicles.begin(),
        vehicles.end(),
        [vehicleId](Vehicle* vehicle) {
            return vehicle->getId() == vehicleId;
        });

    if (it == vehicles.end()) {
        throw std::invalid_argument("Vehicle not found.");
    }

    (*it)->assignOwner(nullptr);
    vehicles.erase(it);
}

bool Customer::ownsVehicle(int vehicleId) const {
    return std::any_of(
        vehicles.begin(),
        vehicles.end(),
        [vehicleId](Vehicle* vehicle) {
            return vehicle->getId() == vehicleId;
        });
}

std::size_t Customer::vehicleCount() const {
    return vehicles.size();
}

int Customer::getId() const {
    return id;
}

std::string Customer::getName() const {
    return name;
}

std::string Customer::getEmail() const {
    return email;
}

CustomerProfile& Customer::getProfile() {
    return profile;
}

const CustomerProfile& Customer::getProfile() const {
    return profile;
}

// ===============================
// 7. Employee
// ===============================

Employee::Employee()
    : id(0), name("Unknown"), email(""),
      monthlySalary(0.0), active(true) {}

Employee::Employee(int id, const std::string& name,
                   const std::string& email, double salary)
    : id(id), name(name), email(email),
      monthlySalary(salary), active(true) {
    if (id <= 0 || name.empty() || email.find('@') == std::string::npos
        || salary < 0) {
        throw std::invalid_argument("Invalid employee information.");
    }
}

void Employee::updateEmail(const std::string& newEmail) {
    if (newEmail.find('@') == std::string::npos) {
        throw std::invalid_argument("Invalid employee email.");
    }
    email = newEmail;
}

void Employee::updateSalary(double newSalary) {
    if (newSalary < 0) {
        throw std::invalid_argument("Salary cannot be negative.");
    }
    monthlySalary = newSalary;
}

void Employee::deactivate() {
    active = false;
}

void Employee::activate() {
    active = true;
}

bool Employee::isActive() const {
    return active;
}

double Employee::calculateAnnualSalary() const {
    return monthlySalary * 12.0;
}

std::string Employee::getRole() const {
    return "Employee";
}

int Employee::getId() const {
    return id;
}

std::string Employee::getName() const {
    return name;
}

// ===============================
// 8. Mechanic
// ===============================

Mechanic::Mechanic()
    : Employee(), skills(), available(true), completedJobs(0) {}

Mechanic::Mechanic(int id, const std::string& name,
                   const std::string& email, double salary)
    : Employee(id, name, email, salary),
      skills(), available(true), completedJobs(0) {}

void Mechanic::addSkill(const std::string& skill) {
    if (skill.empty()) {
        throw std::invalid_argument("Skill cannot be empty.");
    }

    if (!canPerform(skill)) {
        skills.push_back(skill);
    }
}

bool Mechanic::canPerform(const std::string& skill) const {
    return std::find(skills.begin(), skills.end(), skill)
           != skills.end();
}

void Mechanic::setAvailability(bool status) {
    if (!isActive() && status) {
        throw std::invalid_argument(
            "An inactive mechanic cannot become available.");
    }
    available = status;
}

void Mechanic::completeJob() {
    if (!isActive() || !available) {
        throw std::invalid_argument(
            "Mechanic is not available to complete a job.");
    }

    ++completedJobs;
}

int Mechanic::getCompletedJobs() const {
    return completedJobs;
}

bool Mechanic::isAvailable() const {
    return available && isActive();
}

std::string Mechanic::getRole() const {
    return "Mechanic";
}

// ===============================
// 9. MasterMechanic
// ===============================

MasterMechanic::MasterMechanic()
    : Mechanic(), yearsExperience(0), maximumTeamSize(5),
      supervisedMechanics() {}

MasterMechanic::MasterMechanic(
    int id, const std::string& name,
    const std::string& email, double salary,
    int experience, int teamSize)
    : Mechanic(id, name, email, salary),
      yearsExperience(experience),
      maximumTeamSize(teamSize),
      supervisedMechanics() {

    if (experience < 0 || teamSize <= 0) {
        throw std::invalid_argument(
            "Invalid master mechanic information.");
    }
}

void MasterMechanic::superviseMechanic(Mechanic* mechanic) {
    if (mechanic == nullptr) {
        throw std::invalid_argument("Mechanic cannot be null.");
    }

    if (mechanic == this) {
        throw std::invalid_argument(
            "A master mechanic cannot supervise themselves.");
    }

    if (!canSuperviseMore()) {
        throw std::invalid_argument("Supervision team is full.");
    }

    if (std::find(supervisedMechanics.begin(),
                  supervisedMechanics.end(), mechanic)
        != supervisedMechanics.end()) {
        throw std::invalid_argument(
            "Mechanic is already supervised.");
    }

    supervisedMechanics.push_back(mechanic);
}

bool MasterMechanic::canSuperviseMore() const {
    return static_cast<int>(supervisedMechanics.size())
           < maximumTeamSize;
}

int MasterMechanic::getTeamSize() const {
    return static_cast<int>(supervisedMechanics.size());
}

int MasterMechanic::getYearsExperience() const {
    return yearsExperience;
}

std::string MasterMechanic::getRole() const {
    return "Master Mechanic";
}

// ===============================
// 10. ServiceAdvisor
// ===============================

ServiceAdvisor::ServiceAdvisor()
    : Employee(), commissionRate(0.0),
      appointmentsHandled(0), assignedCustomers() {}

ServiceAdvisor::ServiceAdvisor(
    int id, const std::string& name,
    const std::string& email, double salary,
    double commission)
    : Employee(id, name, email, salary),
      commissionRate(commission),
      appointmentsHandled(0), assignedCustomers() {

    if (commission < 0 || commission > 100) {
        throw std::invalid_argument(
            "Commission rate must be between 0 and 100.");
    }
}

void ServiceAdvisor::assignCustomer(Customer* customer) {
    if (customer == nullptr) {
        throw std::invalid_argument("Customer cannot be null.");
    }

    if (std::find(assignedCustomers.begin(),
                  assignedCustomers.end(), customer)
        == assignedCustomers.end()) {
        assignedCustomers.push_back(customer);
    }
}

double ServiceAdvisor::calculateCommission(
    double serviceValue) const {

    if (serviceValue < 0) {
        throw std::invalid_argument(
            "Service value cannot be negative.");
    }

    return serviceValue * commissionRate / 100.0;
}

void ServiceAdvisor::recordAppointment() {
    ++appointmentsHandled;
}

int ServiceAdvisor::getAppointmentsHandled() const {
    return appointmentsHandled;
}

std::size_t ServiceAdvisor::getCustomerCount() const {
    return assignedCustomers.size();
}

std::string ServiceAdvisor::getRole() const {
    return "Service Advisor";
}

// ===============================
// 11. PartsManager
// ===============================

PartsManager::PartsManager()
    : Employee(), minimumStockLevel(5),
      inventoryBudget(0.0), suppliers() {}

PartsManager::PartsManager(
    int id, const std::string& name,
    const std::string& email, double salary,
    int stockLevel, double budget)
    : Employee(id, name, email, salary),
      minimumStockLevel(stockLevel),
      inventoryBudget(budget), suppliers() {

    if (stockLevel < 0 || budget < 0) {
        throw std::invalid_argument(
            "Invalid parts manager settings.");
    }
}

void PartsManager::addSupplier(Supplier* supplier) {
    if (supplier == nullptr) {
        throw std::invalid_argument("Supplier cannot be null.");
    }

    if (std::find(suppliers.begin(), suppliers.end(), supplier)
        == suppliers.end()) {
        suppliers.push_back(supplier);
    }
}

bool PartsManager::isStockLow(int currentStock) const {
    if (currentStock < 0) {
        throw std::invalid_argument(
            "Stock cannot be negative.");
    }

    return currentStock <= minimumStockLevel;
}

bool PartsManager::canPurchase(double amount) const {
    return amount >= 0 && amount <= inventoryBudget;
}

void PartsManager::updateBudget(double newBudget) {
    if (newBudget < 0) {
        throw std::invalid_argument(
            "Budget cannot be negative.");
    }

    inventoryBudget = newBudget;
}

std::size_t PartsManager::getSupplierCount() const {
    return suppliers.size();
}

std::string PartsManager::getRole() const {
    return "Parts Manager";
}

// ===============================
// 12. Cashier
// ===============================

Cashier::Cashier()
    : Employee(), transactionsProcessed(0),
      dailyTotal(0.0), lastServedCustomer(nullptr) {}

Cashier::Cashier(int id, const std::string& name,
                 const std::string& email, double salary)
    : Employee(id, name, email, salary),
      transactionsProcessed(0), dailyTotal(0.0),
      lastServedCustomer(nullptr) {}

void Cashier::processTransaction(double amount) {
    if (!isActive()) {
        throw std::invalid_argument(
            "Inactive cashier cannot process transactions.");
    }

    if (amount <= 0) {
        throw std::invalid_argument(
            "Transaction amount must be positive.");
    }

    dailyTotal += amount;
    ++transactionsProcessed;
}

void Cashier::assignCustomer(Customer* customer) {
    if (customer == nullptr) {
        throw std::invalid_argument("Customer cannot be null.");
    }

    lastServedCustomer = customer;
}

void Cashier::resetDailyTotal() {
    dailyTotal = 0.0;
    transactionsProcessed = 0;
}

double Cashier::getDailyTotal() const {
    return dailyTotal;
}

// ============================================================
// Classes 13-20: Workshop and Repair Management
// ============================================================

// 13. WorkshopManager
WorkshopManager::WorkshopManager()
    : Employee(), yearsExperience(0), monthlyBudget(0.0),
      managedOrders(0) {}

WorkshopManager::WorkshopManager(
    int id, const std::string& name, const std::string& email,
    double salary, int experience, double budget)
    : Employee(id, name, email, salary),
      yearsExperience(experience), monthlyBudget(budget),
      managedOrders(0) {
    if (experience < 0 || budget < 0)
        throw std::invalid_argument("Invalid workshop manager data");
}

void WorkshopManager::assignRepairOrder(RepairOrder* order) {
    if (!order) throw std::invalid_argument("Null repair order");
    if (std::find(repairOrders.begin(), repairOrders.end(), order)
        != repairOrders.end())
        throw std::invalid_argument("Repair order already assigned");
    repairOrders.push_back(order);
}

void WorkshopManager::recordCompletedOrder() {
    ++managedOrders;
}

bool WorkshopManager::canApproveExpense(double amount) const {
    return amount >= 0 && amount <= monthlyBudget;
}

void WorkshopManager::updateMonthlyBudget(double budget) {
    if (budget < 0) throw std::invalid_argument("Invalid budget");
    monthlyBudget = budget;
}

int WorkshopManager::getManagedOrders() const { return managedOrders; }
int WorkshopManager::getYearsExperience() const { return yearsExperience; }
std::size_t WorkshopManager::getRepairOrderCount() const {
    return repairOrders.size();
}
std::string WorkshopManager::getRole() const { return "Workshop Manager"; }


// 14. RepairOrder
RepairOrder::RepairOrder()
    : id(0), estimatedCost(0.0), customer(nullptr),
      vehicle(nullptr), assignedMechanic(nullptr) {
    status = "Pending";
}

RepairOrder::RepairOrder(
    int id, const std::string& description,
    Customer* customer, Vehicle* vehicle)
    : id(id), description(description), status("Pending"),
      estimatedCost(0.0), customer(customer), vehicle(vehicle),
      assignedMechanic(nullptr) {
    if (id <= 0 || description.empty() || !customer || !vehicle)
        throw std::invalid_argument("Invalid repair order data");
}

void RepairOrder::assignMechanic(Mechanic* mechanic) {
    if (!mechanic || !mechanic->isAvailable())
        throw std::invalid_argument("Mechanic is unavailable");
    assignedMechanic = mechanic;
}

void RepairOrder::updateStatus(const std::string& newStatus) {
    if (newStatus != "Pending" && newStatus != "In Progress" &&
        newStatus != "Completed" && newStatus != "Cancelled")
        throw std::invalid_argument("Invalid repair status");
    status = newStatus;
}

void RepairOrder::updateEstimatedCost(double cost) {
    if (cost < 0) throw std::invalid_argument("Invalid repair cost");
    estimatedCost = cost;
}

bool RepairOrder::isCompleted() const { return status == "Completed"; }
bool RepairOrder::isAssigned() const { return assignedMechanic != nullptr; }
int RepairOrder::getId() const { return id; }
std::string RepairOrder::getStatus() const { return status; }
double RepairOrder::getEstimatedCost() const { return estimatedCost; }
Customer* RepairOrder::getCustomer() const { return customer; }
Vehicle* RepairOrder::getVehicle() const { return vehicle; }


// 15. ServiceRequest
ServiceRequest::ServiceRequest()
    : id(0), priority("Normal"), customer(nullptr), vehicle(nullptr) {}

ServiceRequest::ServiceRequest(
    int id, const std::string& service, const std::string& priority,
    Customer* customer, Vehicle* vehicle)
    : id(id), requestedService(service), priority(priority),
      customer(customer), vehicle(vehicle) {
    if (id <= 0 || service.empty() || !customer || !vehicle)
        throw std::invalid_argument("Invalid service request");
    if (priority != "Low" && priority != "Normal" &&
        priority != "High" && priority != "Urgent")
        throw std::invalid_argument("Invalid priority");
}

void ServiceRequest::updatePriority(const std::string& value) {
    if (value != "Low" && value != "Normal" &&
        value != "High" && value != "Urgent")
        throw std::invalid_argument("Invalid priority");
    priority = value;
}

void ServiceRequest::updateNotes(const std::string& value) {
    notes = value;
}

bool ServiceRequest::isUrgent() const { return priority == "Urgent"; }
bool ServiceRequest::hasCustomer() const { return customer != nullptr; }
int ServiceRequest::getId() const { return id; }
std::string ServiceRequest::getRequestedService() const {
    return requestedService;
}
std::string ServiceRequest::getPriority() const { return priority; }


// 16. DiagnosticReport
DiagnosticReport::DiagnosticReport()
    : id(0), criticalIssue(false), preparedBy(nullptr), vehicle(nullptr) {}

DiagnosticReport::DiagnosticReport(
    int id, const std::string& findings,
    const std::string& recommendation,
    Mechanic* mechanic, Vehicle* vehicle)
    : id(id), findings(findings),
      recommendedAction(recommendation), criticalIssue(false),
      preparedBy(mechanic), vehicle(vehicle) {
    if (id <= 0 || findings.empty() || !mechanic || !vehicle)
        throw std::invalid_argument("Invalid diagnostic report");
}

void DiagnosticReport::markCritical() { criticalIssue = true; }
void DiagnosticReport::updateFindings(const std::string& value) {
    if (value.empty()) throw std::invalid_argument("Findings cannot be empty");
    findings = value;
}
void DiagnosticReport::updateRecommendation(const std::string& value) {
    recommendedAction = value;
}
bool DiagnosticReport::requiresImmediateAttention() const {
    return criticalIssue;
}
int DiagnosticReport::getId() const { return id; }
std::string DiagnosticReport::getFindings() const { return findings; }
std::string DiagnosticReport::getRecommendation() const {
    return recommendedAction;
}


// 17. Inspection
Inspection::Inspection()
    : id(0), passed(false), inspector(nullptr), vehicle(nullptr) {}

Inspection::Inspection(
    int id, const std::string& date,
    Mechanic* inspector, Vehicle* vehicle)
    : id(id), inspectionDate(date), passed(false),
      inspector(inspector), vehicle(vehicle) {
    if (id <= 0 || date.empty() || !inspector || !vehicle)
        throw std::invalid_argument("Invalid inspection data");
}

void Inspection::addIssue(const std::string& issue) {
    if (issue.empty()) throw std::invalid_argument("Issue cannot be empty");
    issues.push_back(issue);
    passed = false;
}

void Inspection::markPassed() {
    if (!issues.empty())
        throw std::logic_error("Cannot pass inspection with unresolved issues");
    passed = true;
}

void Inspection::markFailed() { passed = false; }
bool Inspection::isPassed() const { return passed; }
bool Inspection::hasIssues() const { return !issues.empty(); }
std::size_t Inspection::getIssueCount() const { return issues.size(); }
int Inspection::getId() const { return id; }


// 18. RepairTask
RepairTask::RepairTask()
    : id(0), laborHours(0.0), completed(false),
      assignedMechanic(nullptr), repairOrder(nullptr) {}

RepairTask::RepairTask(
    int id, const std::string& description,
    double hours, RepairOrder* order)
    : id(id), description(description), laborHours(hours),
      completed(false), assignedMechanic(nullptr), repairOrder(order) {
    if (id <= 0 || description.empty() || hours < 0 || !order)
        throw std::invalid_argument("Invalid repair task");
}

void RepairTask::assignMechanic(Mechanic* mechanic) {
    if (!mechanic || !mechanic->isAvailable())
        throw std::invalid_argument("Mechanic is unavailable");
    assignedMechanic = mechanic;
}

void RepairTask::completeTask() {
    if (!assignedMechanic)
        throw std::logic_error("Task has no assigned mechanic");
    completed = true;
}

void RepairTask::updateLaborHours(double hours) {
    if (hours < 0) throw std::invalid_argument("Invalid labor hours");
    laborHours = hours;
}

bool RepairTask::isCompleted() const { return completed; }

double RepairTask::calculateLaborCost(double rate) const {
    if (rate < 0) throw std::invalid_argument("Invalid hourly rate");
    return laborHours * rate;
}

int RepairTask::getId() const { return id; }
std::string RepairTask::getDescription() const { return description; }


// 19. Service
Service::Service()
    : id(0), basePrice(0.0), estimatedHours(0.0), category(nullptr) {}

Service::Service(
    int id, const std::string& name, const std::string& description,
    double price, double hours, ServiceCategory* category)
    : id(id), name(name), description(description),
      basePrice(price), estimatedHours(hours), category(category) {
    if (id <= 0 || name.empty() || price < 0 ||
        hours < 0 || !category)
        throw std::invalid_argument("Invalid service data");
}

void Service::updatePrice(double price) {
    if (price < 0) throw std::invalid_argument("Invalid service price");
    basePrice = price;
}

void Service::updateEstimatedHours(double hours) {
    if (hours < 0) throw std::invalid_argument("Invalid estimated hours");
    estimatedHours = hours;
}

double Service::calculatePrice(double taxRate) const {
    if (taxRate < 0) throw std::invalid_argument("Invalid tax rate");
    return basePrice * (1.0 + taxRate / 100.0);
}

bool Service::isAffordable(double budget) const {
    return budget >= basePrice;
}

int Service::getId() const { return id; }
std::string Service::getName() const { return name; }
double Service::getBasePrice() const { return basePrice; }


// 20. ServiceCategory
ServiceCategory::ServiceCategory() : id(0) {}

ServiceCategory::ServiceCategory(
    int id, const std::string& name, const std::string& description)
    : id(id), name(name), description(description) {
    if (id <= 0 || name.empty())
        throw std::invalid_argument("Invalid service category");
}

void ServiceCategory::addService(Service* service) {
    if (!service) throw std::invalid_argument("Null service");
    if (containsService(service->getId()))
        throw std::invalid_argument("Service already exists in category");
    services.push_back(service);
}

bool ServiceCategory::containsService(int serviceId) const {
    return std::any_of(services.begin(), services.end(),
        [serviceId](const Service* service) {
            return service && service->getId() == serviceId;
        });
}

std::size_t ServiceCategory::getServiceCount() const {
    return services.size();
}

void ServiceCategory::updateDescription(const std::string& value) {
    description = value;
}

int ServiceCategory::getId() const { return id; }
std::string ServiceCategory::getName() const { return name; }


int Cashier::getTransactionsProcessed() const {
    return transactionsProcessed;
}

std::string Cashier::getRole() const {
    return "Cashier";
}

// ============================================================
// 21. LaborOperation
// ============================================================

LaborOperation::LaborOperation()
    : id(0), hourlyRate(0), estimatedHours(0) {}

LaborOperation::LaborOperation(int id, const std::string& name,
    const std::string& description, double hourlyRate,
    double estimatedHours)
    : id(id), name(name), description(description),
      hourlyRate(hourlyRate), estimatedHours(estimatedHours) {
    if (id <= 0 || name.empty() || hourlyRate < 0 || estimatedHours < 0)
        throw std::invalid_argument("Invalid labor operation data");
}

void LaborOperation::updateRate(double newRate) {
    if (newRate < 0) throw std::invalid_argument("Invalid rate");
    hourlyRate = newRate;
}

void LaborOperation::updateHours(double hours) {
    if (hours < 0) throw std::invalid_argument("Invalid hours");
    estimatedHours = hours;
}

double LaborOperation::calculateCost() const {
    return hourlyRate * estimatedHours;
}

bool LaborOperation::isWithinBudget(double budget) const {
    return budget >= calculateCost();
}

bool LaborOperation::matchesName(const std::string& searchName) const {
    return name == searchName;
}

int LaborOperation::getId() const { return id; }
std::string LaborOperation::getName() const { return name; }


// ============================================================
// 22. WorkBay
// ============================================================

WorkBay::WorkBay()
    : id(0), occupied(false), maximumVehicleWeight(0),
      assignedMechanic(nullptr) {}

WorkBay::WorkBay(int id, const std::string& name,
    const std::string& location, double maximumVehicleWeight)
    : id(id), name(name), location(location), occupied(false),
      maximumVehicleWeight(maximumVehicleWeight),
      assignedMechanic(nullptr) {
    if (id <= 0 || name.empty() || maximumVehicleWeight <= 0)
        throw std::invalid_argument("Invalid work bay data");
}

bool WorkBay::assignMechanic(Mechanic* mechanic) {
    if (!mechanic || occupied || !mechanic->isAvailable())
        return false;

    assignedMechanic = mechanic;
    occupied = true;
    mechanic->setAvailability(false);
    return true;
}

void WorkBay::releaseMechanic() {
    if (assignedMechanic)
        assignedMechanic->setAvailability(true);

    assignedMechanic = nullptr;
    occupied = false;
}

bool WorkBay::canAcceptVehicle(double vehicleWeight) const {
    return vehicleWeight > 0 && vehicleWeight <= maximumVehicleWeight;
}

void WorkBay::updateLocation(const std::string& newLocation) {
    if (newLocation.empty()) throw std::invalid_argument("Invalid location");
    location = newLocation;
}

void WorkBay::updateMaximumWeight(double weight) {
    if (weight <= 0) throw std::invalid_argument("Invalid weight");
    maximumVehicleWeight = weight;
}

bool WorkBay::isAvailable() const { return !occupied; }
int WorkBay::getId() const { return id; }
std::string WorkBay::getName() const { return name; }


// ============================================================
// 23. Appointment
// ============================================================

Appointment::Appointment()
    : id(0), status("Pending"), customer(nullptr),
      vehicle(nullptr), advisor(nullptr) {}

Appointment::Appointment(int id, const std::string& date,
    const std::string& time, Customer* customer, Vehicle* vehicle)
    : id(id), date(date), time(time), status("Pending"),
      customer(customer), vehicle(vehicle), advisor(nullptr) {
    if (id <= 0 || date.empty() || time.empty() ||
        !customer || !vehicle)
        throw std::invalid_argument("Invalid appointment data");
}

void Appointment::assignAdvisor(ServiceAdvisor* newAdvisor) {
    if (!newAdvisor || !newAdvisor->isActive())
        throw std::invalid_argument("Invalid advisor");
    advisor = newAdvisor;
}

void Appointment::reschedule(const std::string& newDate,
    const std::string& newTime) {
    if (newDate.empty() || newTime.empty())
        throw std::invalid_argument("Invalid appointment time");
    if (status == "Cancelled" || status == "Completed")
        throw std::logic_error("Appointment cannot be rescheduled");
    date = newDate;
    time = newTime;
}

void Appointment::confirm() {
    if (status != "Cancelled" && status != "Completed")
        status = "Confirmed";
}

void Appointment::cancel() {
    if (status == "Completed")
        throw std::logic_error("Completed appointment cannot be cancelled");
    status = "Cancelled";
}

void Appointment::complete() {
    if (status != "Confirmed")
        throw std::logic_error("Appointment must be confirmed first");
    status = "Completed";
}

bool Appointment::isConfirmed() const {
    return status == "Confirmed";
}

bool Appointment::involvesCustomer(const Customer* person) const {
    return customer == person;
}

int Appointment::getId() const { return id; }
std::string Appointment::getStatus() const { return status; }


// ============================================================
// 24. Estimate
// ============================================================

Estimate::Estimate()
    : id(0), laborCost(0), partsCost(0), discount(0),
      taxRate(0), approved(false), repairOrder(nullptr) {}

Estimate::Estimate(int id, double laborCost, double partsCost,
    double taxRate, RepairOrder* repairOrder)
    : id(id), laborCost(laborCost), partsCost(partsCost),
      discount(0), taxRate(taxRate), approved(false),
      repairOrder(repairOrder) {
    if (id <= 0 || laborCost < 0 || partsCost < 0 ||
        taxRate < 0 || !repairOrder)
        throw std::invalid_argument("Invalid estimate data");
}

void Estimate::updateLaborCost(double amount) {
    if (amount < 0) throw std::invalid_argument("Invalid labor cost");
    laborCost = amount;
}

void Estimate::updatePartsCost(double amount) {
    if (amount < 0) throw std::invalid_argument("Invalid parts cost");
    partsCost = amount;
}

void Estimate::applyDiscount(double amount) {
    if (amount < 0 || amount > laborCost + partsCost)
        throw std::invalid_argument("Invalid discount");
    discount = amount;
}

double Estimate::calculateSubtotal() const {
    return laborCost + partsCost - discount;
}

double Estimate::calculateTax() const {
    return calculateSubtotal() * taxRate / 100.0;
}

double Estimate::calculateTotal() const {
    return calculateSubtotal() + calculateTax();
}

void Estimate::approve() { approved = true; }
void Estimate::reject() { approved = false; }
bool Estimate::isApproved() const { return approved; }
int Estimate::getId() const { return id; }


// ============================================================
// 25. Invoice
// ============================================================

Invoice::Invoice()
    : id(0), totalAmount(0), amountPaid(0), paid(false),
      customer(nullptr), repairOrder(nullptr) {}

Invoice::Invoice(int id, const std::string& issueDate,
    const std::string& dueDate, double totalAmount,
    Customer* customer, RepairOrder* repairOrder)
    : id(id), issueDate(issueDate), dueDate(dueDate),
      totalAmount(totalAmount), amountPaid(0), paid(false),
      customer(customer), repairOrder(repairOrder) {
    if (id <= 0 || issueDate.empty() || dueDate.empty() ||
        totalAmount < 0 || !customer || !repairOrder)
        throw std::invalid_argument("Invalid invoice data");
}

void Invoice::recordPayment(double amount) {
    if (amount <= 0 || amount > getOutstandingBalance())
        throw std::invalid_argument("Invalid payment amount");

    amountPaid += amount;
    if (amountPaid >= totalAmount)
        paid = true;
}

void Invoice::updateDueDate(const std::string& newDate) {
    if (newDate.empty()) throw std::invalid_argument("Invalid due date");
    dueDate = newDate;
}

double Invoice::getOutstandingBalance() const {
    return totalAmount - amountPaid;
}

bool Invoice::isOverdue(const std::string& currentDate) const {
    return !paid && currentDate > dueDate;
}

bool Invoice::markAsPaid() {
    if (amountPaid < totalAmount)
        return false;
    paid = true;
    return true;
}

int Invoice::getId() const { return id; }
double Invoice::getTotalAmount() const { return totalAmount; }
bool Invoice::isPaid() const { return paid; }


// ============================================================
// 26. Payment
// ============================================================

Payment::Payment()
    : id(0), amount(0), successful(false), invoice(nullptr) {}

Payment::Payment(int id, double amount,
    const std::string& paymentDate,
    const std::string& paymentMethod, Invoice* invoice)
    : id(id), amount(amount), paymentDate(paymentDate),
      paymentMethod(paymentMethod), successful(false),
      invoice(invoice) {
    if (id <= 0 || amount <= 0 || paymentDate.empty() ||
        paymentMethod.empty() || !invoice)
        throw std::invalid_argument("Invalid payment data");
}

void Payment::approve() {
    if (!invoice)
        throw std::logic_error("Payment has no invoice");

    invoice->recordPayment(amount);
    successful = true;
}

void Payment::decline() {
    successful = false;
}

void Payment::updateReference(const std::string& reference) {
    if (reference.empty())
        throw std::invalid_argument("Invalid transaction reference");
    transactionReference = reference;
}

bool Payment::isSuccessful() const { return successful; }

bool Payment::matchesReference(const std::string& reference) const {
    return transactionReference == reference;
}

double Payment::getAmount() const { return amount; }
int Payment::getId() const { return id; }


// ============================================================
// 27. WarrantyClaim
// ============================================================

WarrantyClaim::WarrantyClaim()
    : id(0), status("Draft"), claimedAmount(0),
      vehicle(nullptr), invoice(nullptr) {}

WarrantyClaim::WarrantyClaim(int id, const std::string& claimDate,
    const std::string& description, double claimedAmount,
    Vehicle* vehicle, Invoice* invoice)
    : id(id), claimDate(claimDate), description(description),
      status("Draft"), claimedAmount(claimedAmount),
      vehicle(vehicle), invoice(invoice) {
    if (id <= 0 || claimDate.empty() || description.empty() ||
        claimedAmount < 0 || !vehicle || !invoice)
        throw std::invalid_argument("Invalid warranty claim data");
}

void WarrantyClaim::submit() {
    if (status != "Draft")
        throw std::logic_error("Claim has already been submitted");
    status = "Pending";
}

void WarrantyClaim::approve() {
    if (status != "Pending")
        throw std::logic_error("Only pending claims can be approved");
    status = "Approved";
}

void WarrantyClaim::reject() {
    if (status != "Pending")
        throw std::logic_error("Only pending claims can be rejected");
    status = "Rejected";
}

void WarrantyClaim::updateDescription(const std::string& newDescription) {
    if (newDescription.empty())
        throw std::invalid_argument("Description cannot be empty");
    description = newDescription;
}

bool WarrantyClaim::isApproved() const {
    return status == "Approved";
}

bool WarrantyClaim::isPending() const {
    return status == "Pending";
}

int WarrantyClaim::getId() const { return id; }
double WarrantyClaim::getClaimedAmount() const { return claimedAmount; }


// ============================================================
// 28. WorkHistory
// ============================================================

WorkHistory::WorkHistory()
    : id(0), totalCost(0), vehicle(nullptr), repairOrder(nullptr) {}

WorkHistory::WorkHistory(int id, const std::string& serviceDate,
    const std::string& workDescription, double totalCost,
    Vehicle* vehicle, RepairOrder* repairOrder)
    : id(id), serviceDate(serviceDate),
      workDescription(workDescription), totalCost(totalCost),
      vehicle(vehicle), repairOrder(repairOrder) {
    if (id <= 0 || serviceDate.empty() || workDescription.empty() ||
        totalCost < 0 || !vehicle || !repairOrder)
        throw std::invalid_argument("Invalid work history data");
}

void WorkHistory::updateDescription(const std::string& newDescription) {
    if (newDescription.empty())
        throw std::invalid_argument("Description cannot be empty");
    workDescription = newDescription;
}

void WorkHistory::updateCost(double newCost) {
    if (newCost < 0)
        throw std::invalid_argument("Invalid work cost");
    totalCost = newCost;
}

bool WorkHistory::matchesDate(const std::string& date) const {
    return serviceDate == date;
}

bool WorkHistory::isExpensive(double threshold) const {
    if (threshold < 0)
        throw std::invalid_argument("Invalid threshold");
    return totalCost > threshold;
}

int WorkHistory::getId() const { return id; }
double WorkHistory::getTotalCost() const { return totalCost; }

std::string WorkHistory::getDescription() const {
    return workDescription;
}


// ============================================================
// 29. MechanicAssignment
// ============================================================

MechanicAssignment::MechanicAssignment()
    : id(0), mechanic(nullptr), task(nullptr),
      workBay(nullptr), active(false) {}

MechanicAssignment::MechanicAssignment(int id, Mechanic* mechanic,
    RepairTask* task, WorkBay* workBay,
    const std::string& assignmentDate)
    : id(id), mechanic(mechanic), task(task),
      workBay(workBay), assignmentDate(assignmentDate),
      active(false) {
    if (id <= 0 || !mechanic || !task || !workBay ||
        assignmentDate.empty())
        throw std::invalid_argument("Invalid mechanic assignment data");
}

void MechanicAssignment::activate() {
    if (!canStart())
        throw std::logic_error("Assignment cannot be activated");

    active = true;
}

void MechanicAssignment::complete() {
    if (!active)
        throw std::logic_error("Assignment is not active");

    task->completeTask();
    workBay->releaseMechanic();
    active = false;
}

void MechanicAssignment::cancel() {
    if (!active)
        throw std::logic_error("Assignment is not active");

    workBay->releaseMechanic();
    active = false;
}

bool MechanicAssignment::canStart() const {
    return mechanic && task && workBay &&
           mechanic->isAvailable() && workBay->isAvailable();
}

bool MechanicAssignment::involvesMechanic(const Mechanic* person) const {
    return mechanic == person;
}

bool MechanicAssignment::involvesTask(const RepairTask* repairTask) const {
    return task == repairTask;
}

int MechanicAssignment::getId() const { return id; }
bool MechanicAssignment::isActive() const { return active; }


// ============================================================
// 30. Part
// ============================================================

Part::Part()
    : id(0), unitPrice(0), quantityInStock(0), category(nullptr) {}

Part::Part(int id, const std::string& name,
    const std::string& partNumber, const std::string& manufacturer,
    double unitPrice, int quantityInStock, PartCategory* category)
    : id(id), name(name), partNumber(partNumber),
      manufacturer(manufacturer), unitPrice(unitPrice),
      quantityInStock(quantityInStock), category(category) {
    if (id <= 0 || name.empty() || partNumber.empty() ||
        manufacturer.empty() || unitPrice < 0 ||
        quantityInStock < 0 || !category)
        throw std::invalid_argument("Invalid part data");
}

void Part::updatePrice(double newPrice) {
    if (newPrice < 0)
        throw std::invalid_argument("Invalid part price");
    unitPrice = newPrice;
}

void Part::addStock(int quantity) {
    if (quantity <= 0)
        throw std::invalid_argument("Invalid stock quantity");
    quantityInStock += quantity;
}

bool Part::removeStock(int quantity) {
    if (quantity <= 0 || quantity > quantityInStock)
        return false;

    quantityInStock -= quantity;
    return true;
}

bool Part::isInStock() const {
    return quantityInStock > 0;
}

bool Part::isBelowMinimum(int minimum) const {
    if (minimum < 0)
        throw std::invalid_argument("Invalid minimum stock level");
    return quantityInStock < minimum;
}

double Part::calculateStockValue() const {
    return unitPrice * quantityInStock;
}

bool Part::matchesPartNumber(const std::string& number) const {
    return partNumber == number;
}

int Part::getId() const { return id; }

int Part::getQuantityInStock() const {
    return quantityInStock;
}

double Part::getUnitPrice() const {
    return unitPrice;
}
// ==================== Class 31: PartCategory ====================

PartCategory::PartCategory()
    : id(0), name(""), description(""),
      defaultMarkup(0.0), active(true) {}

PartCategory::PartCategory(int id, const std::string& name,
                           const std::string& description,
                           double defaultMarkup)
    : id(id), name(name), description(description),
      defaultMarkup(defaultMarkup), active(true) {
    if (defaultMarkup < 0.0) {
        throw std::invalid_argument("Markup cannot be negative");
    }
}

void PartCategory::rename(const std::string& newName) {
    if (newName.empty()) {
        throw std::invalid_argument("Category name cannot be empty");
    }
    name = newName;
}

void PartCategory::updateDescription(const std::string& newDescription) {
    description = newDescription;
}

void PartCategory::updateMarkup(double newMarkup) {
    if (newMarkup < 0.0) {
        throw std::invalid_argument("Markup cannot be negative");
    }
    defaultMarkup = newMarkup;
}

void PartCategory::activate() {
    active = true;
}

void PartCategory::deactivate() {
    active = false;
}

double PartCategory::calculateSellingPrice(double cost) const {
    if (cost < 0.0) {
        throw std::invalid_argument("Cost cannot be negative");
    }
    return cost * (1.0 + defaultMarkup / 100.0);
}

bool PartCategory::matchesName(const std::string& categoryName) const {
    return name == categoryName;
}

bool PartCategory::isActive() const {
    return active;
}

int PartCategory::getId() const {
    return id;
}

std::string PartCategory::getName() const {
    return name;
}


// ==================== Class 32: Supplier ====================

Supplier::Supplier()
    : id(0), name(""), contactPerson(""), phone(""),
      email(""), address(""), rating(0.0), active(true) {}

Supplier::Supplier(int id, const std::string& name,
                   const std::string& contactPerson,
                   const std::string& phone,
                   const std::string& email,
                   const std::string& address)
    : id(id), name(name), contactPerson(contactPerson),
      phone(phone), email(email), address(address),
      rating(0.0), active(true) {
    if (name.empty()) {
        throw std::invalid_argument("Supplier name cannot be empty");
    }
}

void Supplier::updateContact(const std::string& newPhone,
                             const std::string& newEmail) {
    phone = newPhone;
    email = newEmail;
}

void Supplier::updateAddress(const std::string& newAddress) {
    address = newAddress;
}

void Supplier::updateRating(double newRating) {
    if (newRating < 0.0 || newRating > 5.0) {
        throw std::invalid_argument("Rating must be between 0 and 5");
    }
    rating = newRating;
}

void Supplier::activate() {
    active = true;
}

void Supplier::deactivate() {
    active = false;
}

bool Supplier::canSupply() const {
    return active;
}

bool Supplier::matchesName(const std::string& supplierName) const {
    return name == supplierName;
}

bool Supplier::matchesEmail(const std::string& supplierEmail) const {
    return email == supplierEmail;
}

int Supplier::getId() const {
    return id;
}

double Supplier::getRating() const {
    return rating;
}

std::string Supplier::getName() const {
    return name;
}


// ==================== Class 33: PurchaseOrder ====================

PurchaseOrder::PurchaseOrder()
    : id(0), orderDate(""), expectedDeliveryDate(""),
      status("Draft"), quantity(0), unitPrice(0.0),
      totalAmount(0.0), supplier(nullptr), part(nullptr) {}

PurchaseOrder::PurchaseOrder(int id, const std::string& orderDate,
                             const std::string& expectedDeliveryDate,
                             int quantity, double unitPrice,
                             Supplier* supplier, Part* part)
    : id(id), orderDate(orderDate),
      expectedDeliveryDate(expectedDeliveryDate),
      status("Draft"), quantity(quantity), unitPrice(unitPrice),
      totalAmount(0.0), supplier(supplier), part(part) {
    if (quantity <= 0 || unitPrice < 0.0 ||
        supplier == nullptr || part == nullptr) {
        throw std::invalid_argument("Invalid purchase order data");
    }
    calculateTotal();
}

void PurchaseOrder::calculateTotal() {
    totalAmount = quantity * unitPrice;
}

void PurchaseOrder::updateQuantity(int newQuantity) {
    if (newQuantity <= 0) {
        throw std::invalid_argument("Quantity must be positive");
    }
    if (status == "Delivered" || status == "Cancelled") {
        throw std::logic_error("Cannot edit a closed purchase order");
    }
    quantity = newQuantity;
    calculateTotal();
}

void PurchaseOrder::updateUnitPrice(double newPrice) {
    if (newPrice < 0.0) {
        throw std::invalid_argument("Price cannot be negative");
    }
    if (status == "Delivered" || status == "Cancelled") {
        throw std::logic_error("Cannot edit a closed purchase order");
    }
    unitPrice = newPrice;
    calculateTotal();
}

void PurchaseOrder::confirm() {
    if (status != "Draft") {
        throw std::logic_error("Only draft orders can be confirmed");
    }
    if (!supplier->canSupply()) {
        throw std::logic_error("Supplier is inactive");
    }
    status = "Pending";
}

void PurchaseOrder::cancel() {
    if (status == "Delivered") {
        throw std::logic_error("Delivered orders cannot be cancelled");
    }
    status = "Cancelled";
}

void PurchaseOrder::markAsDelivered() {
    if (status != "Pending") {
        throw std::logic_error("Only pending orders can be delivered");
    }
    status = "Delivered";
}

bool PurchaseOrder::isPending() const {
    return status == "Pending";
}

bool PurchaseOrder::isOverdue(const std::string& currentDate) const {
    return status == "Pending" &&
           currentDate > expectedDeliveryDate;
}

bool PurchaseOrder::belongsToSupplier(const Supplier* person) const {
    return supplier == person;
}

int PurchaseOrder::getId() const {
    return id;
}

int PurchaseOrder::getQuantity() const {
    return quantity;
}

double PurchaseOrder::getTotalAmount() const {
    return totalAmount;
}

std::string PurchaseOrder::getStatus() const {
    return status;
}


// ==================== Class 34: GoodsReceipt ====================

GoodsReceipt::GoodsReceipt()
    : id(0), receiptDate(""), quantityReceived(0),
      quantityAccepted(0), quantityRejected(0),
      inspectionNotes(""), purchaseOrder(nullptr), supplier(nullptr) {}

GoodsReceipt::GoodsReceipt(int id, const std::string& receiptDate,
                           int quantityReceived, int quantityAccepted,
                           const std::string& inspectionNotes,
                           PurchaseOrder* purchaseOrder, Supplier* supplier)
    : id(id), receiptDate(receiptDate),
      quantityReceived(quantityReceived),
      quantityAccepted(quantityAccepted),
      quantityRejected(quantityReceived - quantityAccepted),
      inspectionNotes(inspectionNotes),
      purchaseOrder(purchaseOrder), supplier(supplier) {
    if (quantityReceived < 0 || quantityAccepted < 0 ||
        quantityAccepted > quantityReceived ||
        purchaseOrder == nullptr || supplier == nullptr) {
        throw std::invalid_argument("Invalid goods receipt data");
    }
    if (!purchaseOrder->belongsToSupplier(supplier)) {
        throw std::invalid_argument("Supplier does not match purchase order");
    }
}

void GoodsReceipt::updateInspectionNotes(const std::string& notes) {
    inspectionNotes = notes;
}

void GoodsReceipt::acceptAll() {
    quantityAccepted = quantityReceived;
    quantityRejected = 0;
}

void GoodsReceipt::rejectAll() {
    quantityAccepted = 0;
    quantityRejected = quantityReceived;
}

bool GoodsReceipt::isFullyAccepted() const {
    return quantityAccepted == quantityReceived;
}

bool GoodsReceipt::hasRejectedItems() const {
    return quantityRejected > 0;
}

int GoodsReceipt::calculateDifference() const {
    return purchaseOrder->getQuantity() - quantityReceived;
}

bool GoodsReceipt::matchesPurchaseOrder(const PurchaseOrder* order) const {
    return purchaseOrder == order;
}

int GoodsReceipt::getQuantityAccepted() const {
    return quantityAccepted;
}

int GoodsReceipt::getQuantityRejected() const {
    return quantityRejected;
}

int GoodsReceipt::getId() const {
    return id;
}


// ==================== Class 35: Inventory ====================

Inventory::Inventory()
    : id(0), locationName(""), totalPartTypes(0),
      totalUnits(0), minimumStockLevel(0), totalStockValue(0.0) {}

Inventory::Inventory(int id, const std::string& locationName,
                     int minimumStockLevel)
    : id(id), locationName(locationName), totalPartTypes(0),
      totalUnits(0), minimumStockLevel(minimumStockLevel),
      totalStockValue(0.0) {
    if (minimumStockLevel < 0) {
        throw std::invalid_argument("Minimum stock cannot be negative");
    }
}

void Inventory::registerPart(const Part* part) {
    if (part == nullptr) {
        throw std::invalid_argument("Part cannot be null");
    }
    ++totalPartTypes;
    totalUnits += part->getQuantityInStock();
    totalStockValue += part->calculateStockValue();
}

void Inventory::addPartStock(Part* part, int quantity) {
    if (part == nullptr || quantity <= 0) {
        throw std::invalid_argument("Invalid part or quantity");
    }
    part->addStock(quantity);
    totalUnits += quantity;
    totalStockValue += quantity * part->getUnitPrice();
}

bool Inventory::removePartStock(Part* part, int quantity) {
    if (part == nullptr || quantity <= 0) {
        return false;
    }
    if (!part->removeStock(quantity)) {
        return false;
    }
    totalUnits -= quantity;
    totalStockValue -= quantity * part->getUnitPrice();
    return true;
}

void Inventory::updateMinimumStockLevel(int newLevel) {
    if (newLevel < 0) {
        throw std::invalid_argument("Minimum stock cannot be negative");
    }
    minimumStockLevel = newLevel;
}

void Inventory::recalculateStockValue(const Part* part) {
    if (part == nullptr) {
        throw std::invalid_argument("Part cannot be null");
    }
    totalStockValue = part->calculateStockValue();
}

bool Inventory::needsRestocking() const {
    return totalUnits <= minimumStockLevel;
}

bool Inventory::hasCapacityFor(int quantity) const {
    return quantity > 0 && totalUnits + quantity >= totalUnits;
}
int Inventory::getTotalUnits() const {
    return totalUnits;
}

int Inventory::getTotalPartTypes() const {
    return totalPartTypes;
}

double Inventory::getTotalStockValue() const {
    return totalStockValue;
}

int Inventory::getId() const {
    return id;
}

 
// ==================== Class 36: StockItem ====================

StockItem::StockItem()
    : id(0), part(nullptr), quantity(0),
      reorderLevel(0), reservedQuantity(0) {}

StockItem::StockItem(int id, Part* part, int quantity, int reorderLevel)
    : id(id), part(part), quantity(quantity),
      reorderLevel(reorderLevel), reservedQuantity(0) {
    if (id <= 0 || part == nullptr || quantity < 0 || reorderLevel < 0) {
        throw std::invalid_argument("Invalid stock item data.");
    }
}

void StockItem::addStock(int amount) {
    if (amount <= 0) {
        throw std::invalid_argument("Amount must be positive.");
    }

    part->addStock(amount);
    quantity += amount;
}

bool StockItem::removeStock(int amount) {
    if (amount <= 0 || amount > getAvailableQuantity()) {
        return false;
    }

    if (!part->removeStock(amount)) {
        return false;
    }

    quantity -= amount;
    return true;
}

bool StockItem::reserveStock(int amount) {
    if (amount <= 0 || amount > getAvailableQuantity()) {
        return false;
    }

    reservedQuantity += amount;
    return true;
}

bool StockItem::releaseStock(int amount) {
    if (amount <= 0 || amount > reservedQuantity) {
        return false;
    }

    reservedQuantity -= amount;
    return true;
}

bool StockItem::fulfillReservation(int amount) {
    if (amount <= 0 || amount > reservedQuantity) {
        return false;
    }

    if (!part->removeStock(amount)) {
        return false;
    }

    reservedQuantity -= amount;
    quantity -= amount;
    return true;
}

void StockItem::updateReorderLevel(int newLevel) {
    if (newLevel < 0) {
        throw std::invalid_argument("Reorder level cannot be negative.");
    }

    reorderLevel = newLevel;
}

bool StockItem::needsRestocking() const {
    return quantity <= reorderLevel;
}

bool StockItem::hasAvailableStock(int amount) const {
    return amount > 0 && amount <= getAvailableQuantity();
}

int StockItem::getAvailableQuantity() const {
    return quantity - reservedQuantity;
}

int StockItem::getQuantity() const {
    return quantity;
}

int StockItem::getReservedQuantity() const {
    return reservedQuantity;
}

double StockItem::calculateStockValue() const {
    return quantity * part->getUnitPrice();
}

bool StockItem::belongsToPart(const Part* otherPart) const {
    return part == otherPart;
}

int StockItem::getId() const {
    return id;
}


// ==================== Class 37: Warehouse ====================

Warehouse::Warehouse()
    : id(0), capacity(0), currentUnits(0), inventory(nullptr) {}

Warehouse::Warehouse(int id, const std::string& name,
                     const std::string& address,
                     int capacity, Inventory* inventory)
    : id(id), name(name), address(address),
      capacity(capacity), currentUnits(0), inventory(inventory) {
    if (id <= 0 || name.empty() || address.empty() ||
        capacity <= 0 || inventory == nullptr) {
        throw std::invalid_argument("Invalid warehouse data.");
    }
}

void Warehouse::rename(const std::string& newName) {
    if (newName.empty()) {
        throw std::invalid_argument("Warehouse name cannot be empty.");
    }
    name = newName;
}

void Warehouse::updateAddress(const std::string& newAddress) {
    if (newAddress.empty()) {
        throw std::invalid_argument("Address cannot be empty.");
    }
    address = newAddress;
}

bool Warehouse::storeUnits(int amount) {
    if (!hasCapacityFor(amount)) {
        return false;
    }

    currentUnits += amount;
    return true;
}

bool Warehouse::removeUnits(int amount) {
    if (amount <= 0 || amount > currentUnits) {
        return false;
    }

    currentUnits -= amount;
    return true;
}

bool Warehouse::hasCapacityFor(int amount) const {
    return amount > 0 && amount <= capacity - currentUnits;
}

bool Warehouse::isEmpty() const {
    return currentUnits == 0;
}

bool Warehouse::isFull() const {
    return currentUnits >= capacity;
}

double Warehouse::calculateUtilization() const {
    if (capacity == 0) {
        return 0.0;
    }

    return (static_cast<double>(currentUnits) / capacity) * 100.0;
}

int Warehouse::getAvailableCapacity() const {
    return capacity - currentUnits;
}

int Warehouse::getCurrentUnits() const {
    return currentUnits;
}

int Warehouse::getId() const {
    return id;
}

std::string Warehouse::getName() const {
    return name;
}


// ==================== Class 38: StorageLocation ====================

StorageLocation::StorageLocation()
    : id(0), capacity(0), currentUnits(0), warehouse(nullptr) {}

StorageLocation::StorageLocation(int id, const std::string& code,
                                 const std::string& zone,
                                 int capacity, Warehouse* warehouse)
    : id(id), code(code), zone(zone), capacity(capacity),
      currentUnits(0), warehouse(warehouse) {
    if (id <= 0 || code.empty() || zone.empty() ||
        capacity <= 0 || warehouse == nullptr) {
        throw std::invalid_argument("Invalid storage location data.");
    }
}

void StorageLocation::rename(const std::string& newCode) {
    if (newCode.empty()) {
        throw std::invalid_argument("Location code cannot be empty.");
    }
    code = newCode;
}

void StorageLocation::changeZone(const std::string& newZone) {
    if (newZone.empty()) {
        throw std::invalid_argument("Zone cannot be empty.");
    }
    zone = newZone;
}

bool StorageLocation::storeUnits(int amount) {
    if (!hasSpaceFor(amount)) {
        return false;
    }

    if (!warehouse->storeUnits(amount)) {
        return false;
    }

    currentUnits += amount;
    return true;
}

bool StorageLocation::removeUnits(int amount) {
    if (amount <= 0 || amount > currentUnits) {
        return false;
    }

    if (!warehouse->removeUnits(amount)) {
        return false;
    }

    currentUnits -= amount;
    return true;
}

bool StorageLocation::hasSpaceFor(int amount) const {
    return amount > 0 && amount <= capacity - currentUnits;
}

bool StorageLocation::isEmpty() const {
    return currentUnits == 0;
}

bool StorageLocation::isFull() const {
    return currentUnits >= capacity;
}

int StorageLocation::getAvailableSpace() const {
    return capacity - currentUnits;
}

int StorageLocation::getCurrentUnits() const {
    return currentUnits;
}

bool StorageLocation::belongsToWarehouse(const Warehouse* other) const {
    return warehouse == other;
}

std::string StorageLocation::getCode() const {
    return code;
}

int StorageLocation::getId() const {
    return id;
}


// ==================== Class 39: StockMovement ====================

StockMovement::StockMovement()
    : id(0), quantity(0), stockItem(nullptr),
      source(nullptr), destination(nullptr) {}

StockMovement::StockMovement(int id, const std::string& movementDate,
                             const std::string& movementType,
                             int quantity, const std::string& reason,
                             StockItem* stockItem,
                             StorageLocation* source,
                             StorageLocation* destination)
    : id(id), movementDate(movementDate),
      movementType(movementType), quantity(quantity),
      reason(reason), stockItem(stockItem),
      source(source), destination(destination) {
    if (id <= 0 || movementDate.empty() || quantity <= 0 ||
        reason.empty() || stockItem == nullptr) {
        throw std::invalid_argument("Invalid stock movement data.");
    }

    if (movementType != "Incoming" &&
        movementType != "Outgoing" &&
        movementType != "Transfer") {
        throw std::invalid_argument("Unknown stock movement type.");
    }

    if ((movementType == "Incoming" &&
         (source != nullptr || destination == nullptr)) ||
        (movementType == "Outgoing" &&
         (source == nullptr || destination != nullptr)) ||
        (movementType == "Transfer" &&
         (source == nullptr || destination == nullptr ||
          source == destination))) {
        throw std::invalid_argument("Invalid movement locations.");
    }
}

bool StockMovement::execute() {
    if (movementType == "Incoming") {
        if (!destination->storeUnits(quantity)) {
            return false;
        }

        try {
            stockItem->addStock(quantity);
        } catch (...) {
            destination->removeUnits(quantity);
            throw;
        }

        return true;
    }

    if (movementType == "Outgoing") {
        if (!stockItem->removeStock(quantity)) {
            return false;
        }

        if (!source->removeUnits(quantity)) {
            stockItem->addStock(quantity);
            return false;
        }

        return true;
    }

    if (movementType == "Transfer") {
        if (source->getCurrentUnits() < quantity ||
            !destination->hasSpaceFor(quantity)) {
            return false;
        }

        if (!source->removeUnits(quantity)) {
            return false;
        }

        if (!destination->storeUnits(quantity)) {
            source->storeUnits(quantity);
            return false;
        }

        return true;
    }

    return false;
}

void StockMovement::updateReason(const std::string& newReason) {
    if (newReason.empty()) {
        throw std::invalid_argument("Movement reason cannot be empty.");
    }
    reason = newReason;
}

bool StockMovement::isIncoming() const {
    return movementType == "Incoming";
}

bool StockMovement::isOutgoing() const {
    return movementType == "Outgoing";
}

bool StockMovement::isTransfer() const {
    return movementType == "Transfer";
}

bool StockMovement::involvesLocation(
    const StorageLocation* location) const {
    return location != nullptr &&
           (source == location || destination == location);
}

int StockMovement::getQuantity() const {
    return quantity;
}

int StockMovement::getId() const {
    return id;
}

std::string StockMovement::getMovementType() const {
    return movementType;
}

std::string StockMovement::getDate() const {
    return movementDate;
}


// ==================== Class 40: PartReservation ====================

PartReservation::PartReservation()
    : id(0), quantity(0), stockItem(nullptr), repairOrder(nullptr),
      status("Pending") {}

PartReservation::PartReservation(
    int id, const std::string& reservationDate,
    int quantity, StockItem* stockItem,
    RepairOrder* repairOrder)
    : id(id), reservationDate(reservationDate),
      quantity(quantity), status("Pending"),
      stockItem(stockItem), repairOrder(repairOrder) {
    if (id <= 0 || reservationDate.empty() || quantity <= 0 ||
        stockItem == nullptr || repairOrder == nullptr) {
        throw std::invalid_argument("Invalid part reservation data.");
    }
}

bool PartReservation::reserve() {
    if (status != "Pending") {
        return false;
    }

    if (!stockItem->reserveStock(quantity)) {
        return false;
    }

    status = "Reserved";
    return true;
}

bool PartReservation::release() {
    if (status != "Reserved") {
        return false;
    }

    if (!stockItem->releaseStock(quantity)) {
        return false;
    }

    status = "Released";
    return true;
}

bool PartReservation::fulfill() {
    if (status != "Reserved") {
        return false;
    }

    if (!stockItem->fulfillReservation(quantity)) {
        return false;
    }

    status = "Fulfilled";
    return true;
}

void PartReservation::cancel() {
    if (status == "Reserved") {
        stockItem->releaseStock(quantity);
    }

    if (status == "Pending" || status == "Reserved") {
        status = "Cancelled";
    }
}

bool PartReservation::isActive() const {
    return status == "Reserved";
}

bool PartReservation::isFulfilled() const {
    return status == "Fulfilled";
}

bool PartReservation::belongsToOrder(const RepairOrder* order) const {
    return repairOrder == order;
}

int PartReservation::getQuantity() const {
    return quantity;
}

int PartReservation::getId() const {
    return id;
}

std::string PartReservation::getStatus() const {
    return status;
}


// ============================================================
// Classes 41-45: Workshop Tools and Equipment Management
// ============================================================

// Class 41: Tool

Tool::Tool()
    : id(0), name("Unnamed Tool"), serialNumber(""),
      condition("Good"), available(true), assignedMechanic(nullptr) {}

Tool::Tool(int id, const std::string& name,
           const std::string& serialNumber,
           const std::string& condition)
    : id(id), name(name), serialNumber(serialNumber),
      condition(condition), available(true), assignedMechanic(nullptr) {
    if (id <= 0 || name.empty() || condition.empty()) {
        throw std::invalid_argument("Invalid tool information");
    }
}

bool Tool::assignToMechanic(Mechanic* mechanic) {
    if (!available || mechanic == nullptr) return false;
    assignedMechanic = mechanic;
    available = false;
    return true;
}

void Tool::returnTool() {
    assignedMechanic = nullptr;
    available = true;
}

void Tool::updateCondition(const std::string& newCondition) {
    if (newCondition.empty()) {
        throw std::invalid_argument("Condition cannot be empty");
    }
    condition = newCondition;
    if (needsReplacement()) {
        available = false;
    }
}

void Tool::markAvailable() {
    if (!needsReplacement()) available = true;
}

void Tool::markUnavailable() {
    available = false;
}

bool Tool::isAvailable() const {
    return available;
}

bool Tool::needsReplacement() const {
    return condition == "Damaged" || condition == "Unusable";
}

bool Tool::isAssignedTo(const Mechanic* mechanic) const {
    return assignedMechanic == mechanic && mechanic != nullptr;
}

std::string Tool::getCondition() const { return condition; }
std::string Tool::getName() const { return name; }
std::string Tool::getSerialNumber() const { return serialNumber; }
int Tool::getId() const { return id; }


// Class 42: Equipment

Equipment::Equipment()
    : id(0), name("Unnamed Equipment"), manufacturer("Unknown"),
      status("Operational"), operatingHours(0.0),
      maximumOperatingHours(1000.0), operational(true) {}

Equipment::Equipment(int id, const std::string& name,
                     const std::string& manufacturer,
                     double maximumOperatingHours)
    : id(id), name(name), manufacturer(manufacturer),
      status("Operational"), operatingHours(0.0),
      maximumOperatingHours(maximumOperatingHours), operational(true) {
    if (id <= 0 || name.empty() || manufacturer.empty() ||
        maximumOperatingHours <= 0.0) {
        throw std::invalid_argument("Invalid equipment information");
    }
}

void Equipment::updateStatus(const std::string& newStatus) {
    if (newStatus.empty()) {
        throw std::invalid_argument("Status cannot be empty");
    }
    status = newStatus;
}

void Equipment::recordOperatingHours(double hours) {
    if (hours <= 0.0 || operatingHours + hours > maximumOperatingHours) {
        throw std::invalid_argument("Invalid operating hours");
    }
    operatingHours += hours;
    if (requiresMaintenance()) {
        status = "Maintenance Required";
    }
}

void Equipment::resetOperatingHours() {
    operatingHours = 0.0;
    status = "Operational";
    operational = true;
}

void Equipment::setOperational(bool value) {
    operational = value;
}

bool Equipment::requiresMaintenance() const {
    return operatingHours >= maximumOperatingHours;
}

bool Equipment::isOperational() const {
    return operational;
}

bool Equipment::canOperateFor(double hours) const {
    return operational && hours > 0.0 &&
           hours <= getRemainingOperatingHours();
}

double Equipment::getRemainingOperatingHours() const {
    return maximumOperatingHours - operatingHours;
}

double Equipment::getOperatingHours() const {
    return operatingHours;
}

std::string Equipment::getStatus() const { return status; }
std::string Equipment::getName() const { return name; }
int Equipment::getId() const { return id; }


// Class 43: EquipmentMaintenance

EquipmentMaintenance::EquipmentMaintenance()
    : id(0), maintenanceDate(""), description(""),
      status("Scheduled"), cost(0.0),
      equipment(nullptr), technician(nullptr) {}

EquipmentMaintenance::EquipmentMaintenance(
    int id, const std::string& maintenanceDate,
    const std::string& description, Equipment* equipment,
    Employee* technician, double cost)
    : id(id), maintenanceDate(maintenanceDate),
      description(description), status("Scheduled"),
      cost(cost), equipment(equipment), technician(technician) {
    if (id <= 0 || maintenanceDate.empty() || description.empty() ||
        equipment == nullptr || cost < 0.0) {
        throw std::invalid_argument("Invalid equipment maintenance information");
    }
}

void EquipmentMaintenance::assignTechnician(Employee* newTechnician) {
    technician = newTechnician;
}

void EquipmentMaintenance::updateDescription(const std::string& newDescription) {
    if (newDescription.empty()) {
        throw std::invalid_argument("Description cannot be empty");
    }
    description = newDescription;
}

void EquipmentMaintenance::updateCost(double newCost) {
    if (newCost < 0.0) {
        throw std::invalid_argument("Cost cannot be negative");
    }
    cost = newCost;
}

bool EquipmentMaintenance::startMaintenance() {
    if (status != "Scheduled" || equipment == nullptr) return false;
    status = "In Progress";
    equipment->setOperational(false);
    equipment->updateStatus("Under Maintenance");
    return true;
}

bool EquipmentMaintenance::completeMaintenance() {
    if (status != "In Progress" || equipment == nullptr) return false;
    status = "Completed";
    equipment->setOperational(true);
    equipment->updateStatus("Operational");
    return true;
}

void EquipmentMaintenance::cancelMaintenance() {
    if (status == "Scheduled" || status == "In Progress") {
        status = "Cancelled";
        if (equipment != nullptr) {
            equipment->setOperational(true);
            equipment->updateStatus("Operational");
        }
    }
}

bool EquipmentMaintenance::isCompleted() const {
    return status == "Completed";
}

bool EquipmentMaintenance::isOverdue(const std::string& currentDate) const {
    return !currentDate.empty() &&
           currentDate > maintenanceDate &&
           status != "Completed" && status != "Cancelled";
}

bool EquipmentMaintenance::belongsToEquipment(const Equipment* other) const {
    return equipment == other && other != nullptr;
}

double EquipmentMaintenance::getCost() const { return cost; }
std::string EquipmentMaintenance::getStatus() const { return status; }
int EquipmentMaintenance::getId() const { return id; }


// Class 44: EquipmentCalibration

EquipmentCalibration::EquipmentCalibration()
    : id(0), calibrationDate(""), nextCalibrationDate(""),
      result("Pending"), valid(false),
      equipment(nullptr), technician(nullptr) {}

EquipmentCalibration::EquipmentCalibration(
    int id, const std::string& calibrationDate,
    const std::string& nextCalibrationDate,
    Equipment* equipment, Employee* technician)
    : id(id), calibrationDate(calibrationDate),
      nextCalibrationDate(nextCalibrationDate),
      result("Pending"), valid(false),
      equipment(equipment), technician(technician) {
    if (id <= 0 || calibrationDate.empty() ||
        nextCalibrationDate.empty() || equipment == nullptr) {
        throw std::invalid_argument("Invalid equipment calibration information");
    }
}

void EquipmentCalibration::recordResult(const std::string& newResult) {
    if (newResult.empty()) {
        throw std::invalid_argument("Calibration result cannot be empty");
    }
    result = newResult;
    valid = false;
}

void EquipmentCalibration::assignTechnician(Employee* newTechnician) {
    technician = newTechnician;
}

void EquipmentCalibration::updateNextCalibrationDate(const std::string& newDate) {
    if (newDate.empty() || newDate <= calibrationDate) {
        throw std::invalid_argument("Invalid next calibration date");
    }
    nextCalibrationDate = newDate;
}

bool EquipmentCalibration::approveCalibration() {
    if (result != "Passed" || equipment == nullptr || technician == nullptr) {
        return false;
    }
    valid = true;
    return true;
}

void EquipmentCalibration::invalidateCalibration() {
    valid = false;
    result = "Failed";
}

bool EquipmentCalibration::isCalibrationDue(const std::string& currentDate) const {
    return !currentDate.empty() && currentDate >= nextCalibrationDate;
}

bool EquipmentCalibration::isValid() const {
    return valid;
}

bool EquipmentCalibration::belongsToEquipment(const Equipment* other) const {
    return equipment == other && other != nullptr;
}

std::string EquipmentCalibration::getResult() const { return result; }
std::string EquipmentCalibration::getNextCalibrationDate() const {
    return nextCalibrationDate;
}
int EquipmentCalibration::getId() const { return id; }


// Class 45: VehicleLift

VehicleLift::VehicleLift()
    : id(0), name("Unnamed Lift"), maximumWeight(3000.0),
      occupied(false), operational(true), currentVehicle(nullptr) {}

VehicleLift::VehicleLift(int id, const std::string& name,
                         double maximumWeight)
    : id(id), name(name), maximumWeight(maximumWeight),
      occupied(false), operational(true), currentVehicle(nullptr) {
    if (id <= 0 || name.empty() || maximumWeight <= 0.0) {
        throw std::invalid_argument("Invalid vehicle lift information");
    }
}

bool VehicleLift::liftVehicle(Vehicle* vehicle, double vehicleWeight) {
    if (vehicle == nullptr || occupied || !operational ||
        !canLift(vehicleWeight)) {
        return false;
    }
    currentVehicle = vehicle;
    occupied = true;
    return true;
}

void VehicleLift::lowerVehicle() {
    currentVehicle = nullptr;
    occupied = false;
}

void VehicleLift::setOperational(bool value) {
    if (occupied && !value) return;
    operational = value;
}

void VehicleLift::updateMaximumWeight(double newMaximumWeight) {
    if (newMaximumWeight <= 0.0 || occupied) {
        throw std::invalid_argument("Cannot update lift capacity");
    }
    maximumWeight = newMaximumWeight;
}

bool VehicleLift::canLift(double vehicleWeight) const {
    return operational && !occupied &&
           vehicleWeight > 0.0 && vehicleWeight <= maximumWeight;
}

bool VehicleLift::isOccupied() const { return occupied; }
bool VehicleLift::isOperational() const { return operational; }

bool VehicleLift::isSuitableFor(double vehicleWeight) const {
    return vehicleWeight > 0.0 && vehicleWeight <= maximumWeight;
}

Vehicle* VehicleLift::getCurrentVehicle() const { return currentVehicle; }
double VehicleLift::getMaximumWeight() const { return maximumWeight; }
std::string VehicleLift::getName() const { return name; }
int VehicleLift::getId() const { return id; }


// ============================================================
// Classes 46-50: Diagnostics, Scheduling and Quality Control
// ============================================================

// Class 46: DiagnosticDevice

DiagnosticDevice::DiagnosticDevice()
    : id(0), name("Unnamed Device"), manufacturer("Unknown"),
      deviceType("General"), status("Ready"), batteryLevel(100.0),
      connected(false), connectedVehicle(nullptr) {}

DiagnosticDevice::DiagnosticDevice(
    int id, const std::string& name,
    const std::string& manufacturer,
    const std::string& deviceType)
    : id(id), name(name), manufacturer(manufacturer),
      deviceType(deviceType), status("Ready"), batteryLevel(100.0),
      connected(false), connectedVehicle(nullptr) {
    if (id <= 0 || name.empty() || manufacturer.empty() ||
        deviceType.empty()) {
        throw std::invalid_argument("Invalid diagnostic device information");
    }
}

bool DiagnosticDevice::connectToVehicle(Vehicle* vehicle) {
    if (vehicle == nullptr || connected || !isReady()) return false;
    connectedVehicle = vehicle;
    connected = true;
    status = "Connected";
    return true;
}

void DiagnosticDevice::disconnect() {
    connectedVehicle = nullptr;
    connected = false;
    status = "Ready";
}

void DiagnosticDevice::updateBatteryLevel(double level) {
    if (level < 0.0 || level > 100.0) {
        throw std::invalid_argument("Battery level must be between 0 and 100");
    }
    batteryLevel = level;
    if (batteryLevel == 0.0) {
        status = "Low Battery";
    }
}

void DiagnosticDevice::updateStatus(const std::string& newStatus) {
    if (newStatus.empty()) {
        throw std::invalid_argument("Status cannot be empty");
    }
    status = newStatus;
}

bool DiagnosticDevice::runDiagnostic() {
    if (!connected || connectedVehicle == nullptr || !isReady()) {
        return false;
    }
    status = "Diagnostic Complete";
    return true;
}

bool DiagnosticDevice::isConnected() const {
    return connected;
}

bool DiagnosticDevice::isReady() const {
    return batteryLevel > 0.0 &&
           status != "Out of Service" &&
           status != "Low Battery";
}

bool DiagnosticDevice::hasLowBattery() const {
    return batteryLevel < 20.0;
}

Vehicle* DiagnosticDevice::getConnectedVehicle() const {
    return connectedVehicle;
}

double DiagnosticDevice::getBatteryLevel() const {
    return batteryLevel;
}

std::string DiagnosticDevice::getStatus() const { return status; }
std::string DiagnosticDevice::getName() const { return name; }
int DiagnosticDevice::getId() const { return id; }


// Class 47: Shift

Shift::Shift()
    : id(0), name("Unnamed Shift"), startTime("08:00"),
      endTime("16:00"), date(""), maximumEmployees(10),
      assignedEmployees(0), active(true) {}

Shift::Shift(int id, const std::string& name,
             const std::string& startTime,
             const std::string& endTime,
             const std::string& date,
             int maximumEmployees)
    : id(id), name(name), startTime(startTime),
      endTime(endTime), date(date),
      maximumEmployees(maximumEmployees),
      assignedEmployees(0), active(true) {
    if (id <= 0 || name.empty() || startTime.empty() ||
        endTime.empty() || date.empty() || maximumEmployees <= 0 ||
        endTime <= startTime) {
        throw std::invalid_argument("Invalid shift information");
    }
}

bool Shift::assignEmployee() {
    if (!active || !hasCapacity()) return false;
    ++assignedEmployees;
    return true;
}

bool Shift::removeEmployee() {
    if (assignedEmployees <= 0) return false;
    --assignedEmployees;
    return true;
}

void Shift::activate() {
    active = true;
}

void Shift::deactivate() {
    active = false;
}

void Shift::updateTimes(const std::string& newStart,
                        const std::string& newEnd) {
    if (newStart.empty() || newEnd.empty() || newEnd <= newStart) {
        throw std::invalid_argument("Invalid shift times");
    }
    startTime = newStart;
    endTime = newEnd;
}

bool Shift::hasCapacity() const {
    return assignedEmployees < maximumEmployees;
}

bool Shift::isActive() const {
    return active;
}

bool Shift::containsTime(const std::string& time) const {
    return time >= startTime && time < endTime;
}

int Shift::getAvailablePositions() const {
    return maximumEmployees - assignedEmployees;
}

int Shift::getAssignedEmployees() const {
    return assignedEmployees;
}

std::string Shift::getName() const { return name; }
std::string Shift::getDate() const { return date; }
int Shift::getId() const { return id; }


// Class 48: WorkSchedule

WorkSchedule::WorkSchedule()
    : id(0), weekStarting(""), maximumShifts(10),
      published(false) {}

WorkSchedule::WorkSchedule(int id,
                           const std::string& weekStarting,
                           int maximumShifts)
    : id(id), weekStarting(weekStarting),
      maximumShifts(maximumShifts), published(false) {
    if (id <= 0 || weekStarting.empty() || maximumShifts <= 0) {
        throw std::invalid_argument("Invalid work schedule information");
    }
}

bool WorkSchedule::addShift(Shift* shift) {
    if (shift == nullptr || published ||
        static_cast<int>(shifts.size()) >= maximumShifts ||
        containsShift(shift->getId())) {
        return false;
    }
    shifts.push_back(shift);
    return true;
}

bool WorkSchedule::removeShift(int shiftId) {
    if (published) return false;

    for (auto it = shifts.begin(); it != shifts.end(); ++it) {
        if (*it != nullptr && (*it)->getId() == shiftId) {
            shifts.erase(it);
            return true;
        }
    }
    return false;
}

bool WorkSchedule::publish() {
    if (shifts.empty()) return false;
    published = true;
    return true;
}

void WorkSchedule::unpublish() {
    published = false;
}

bool WorkSchedule::containsShift(int shiftId) const {
    for (const Shift* shift : shifts) {
        if (shift != nullptr && shift->getId() == shiftId) {
            return true;
        }
    }
    return false;
}

Shift* WorkSchedule::findShift(int shiftId) const {
    for (Shift* shift : shifts) {
        if (shift != nullptr && shift->getId() == shiftId) {
            return shift;
        }
    }
    return nullptr;
}

int WorkSchedule::countActiveShifts() const {
    int count = 0;
    for (const Shift* shift : shifts) {
        if (shift != nullptr && shift->isActive()) ++count;
    }
    return count;
}

int WorkSchedule::countAvailablePositions() const {
    int count = 0;
    for (const Shift* shift : shifts) {
        if (shift != nullptr && shift->isActive()) {
            count += shift->getAvailablePositions();
        }
    }
    return count;
}

bool WorkSchedule::hasCapacity() const {
    return static_cast<int>(shifts.size()) < maximumShifts;
}

std::size_t WorkSchedule::getShiftCount() const {
    return shifts.size();
}

std::string WorkSchedule::getWeekStarting() const {
    return weekStarting;
}

bool WorkSchedule::isPublished() const {
    return published;
}

int WorkSchedule::getId() const {
    return id;
}


// Class 49: QualityCheck

QualityCheck::QualityCheck()
    : id(0), inspectionDate(""), description(""),
      result("Pending"), comments(""),
      repairOrder(nullptr), inspector(nullptr), approved(false) {}

QualityCheck::QualityCheck(
    int id, const std::string& inspectionDate,
    const std::string& description,
    RepairOrder* repairOrder, Employee* inspector)
    : id(id), inspectionDate(inspectionDate),
      description(description), result("Pending"),
      comments(""), repairOrder(repairOrder),
      inspector(inspector), approved(false) {
    if (id <= 0 || inspectionDate.empty() || description.empty() ||
        repairOrder == nullptr) {
        throw std::invalid_argument("Invalid quality check information");
    }
}

void QualityCheck::recordResult(const std::string& newResult) {
    if (newResult.empty()) {
        throw std::invalid_argument("Result cannot be empty");
    }
    result = newResult;
    approved = false;
}

void QualityCheck::updateComments(const std::string& newComments) {
    comments = newComments;
}

void QualityCheck::assignInspector(Employee* newInspector) {
    inspector = newInspector;
}

bool QualityCheck::approve() {
    if (result != "Passed" || inspector == nullptr ||
        repairOrder == nullptr) {
        return false;
    }
    approved = true;
    return true;
}

void QualityCheck::reject() {
    result = "Failed";
    approved = false;
}

bool QualityCheck::isApproved() const {
    return approved;
}

bool QualityCheck::isPassed() const {
    return result == "Passed";
}

bool QualityCheck::belongsToOrder(const RepairOrder* order) const {
    return repairOrder == order && order != nullptr;
}

std::string QualityCheck::getResult() const { return result; }
std::string QualityCheck::getComments() const { return comments; }
std::string QualityCheck::getDescription() const { return description; }
int QualityCheck::getId() const { return id; }


// Class 50: CustomerFeedback

CustomerFeedback::CustomerFeedback()
    : id(0), rating(0), comments(""), feedbackDate(""),
      category("General"), customer(nullptr),
      repairOrder(nullptr), reviewed(false) {}

CustomerFeedback::CustomerFeedback(
    int id, int rating, const std::string& comments,
    const std::string& feedbackDate,
    const std::string& category,
    Customer* customer, RepairOrder* repairOrder)
    : id(id), rating(rating), comments(comments),
      feedbackDate(feedbackDate), category(category),
      customer(customer), repairOrder(repairOrder),
      reviewed(false) {
    if (id <= 0 || rating < 1 || rating > 5 ||
        feedbackDate.empty() || category.empty() ||
        customer == nullptr || repairOrder == nullptr) {
        throw std::invalid_argument("Invalid customer feedback information");
    }
}

void CustomerFeedback::updateRating(int newRating) {
    if (newRating < 1 || newRating > 5) {
        throw std::invalid_argument("Rating must be between 1 and 5");
    }
    rating = newRating;
    reviewed = false;
}

void CustomerFeedback::updateComments(const std::string& newComments) {
    comments = newComments;
    reviewed = false;
}

void CustomerFeedback::markReviewed() {
    reviewed = true;
}

void CustomerFeedback::markUnreviewed() {
    reviewed = false;
}

bool CustomerFeedback::isPositive() const {
    return rating >= 4;
}

bool CustomerFeedback::isNegative() const {
    return rating <= 2 && rating > 0;
}

bool CustomerFeedback::isReviewed() const {
    return reviewed;
}

bool CustomerFeedback::belongsToCustomer(const Customer* other) const {
    return customer == other && other != nullptr;
}

bool CustomerFeedback::belongsToOrder(const RepairOrder* order) const {
    return repairOrder == order && order != nullptr;
}

std::string CustomerFeedback::getComments() const { return comments; }
std::string CustomerFeedback::getCategory() const { return category; }
std::string CustomerFeedback::getFeedbackDate() const { return feedbackDate; }
int CustomerFeedback::getRating() const { return rating; }
int CustomerFeedback::getId() const { return id; }

// ============================================================

