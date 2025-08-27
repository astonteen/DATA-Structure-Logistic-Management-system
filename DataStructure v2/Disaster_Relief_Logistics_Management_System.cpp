#include <iostream>
#include <string>
#include <limits>
#include <fstream>
#include <ctime>
#include <iomanip>
using namespace std;

// Structures for each component
struct SupplyBox {
    int id;
    std::string type;
    int quantity;
    std::string description;  // Added description field
    SupplyBox* next;
    SupplyBox(int i, std::string t, int q, std::string d) : id(i), type(t), quantity(q), description(d), next(nullptr) {}
};

struct Volunteer {
    int id;  // Added ID field
    std::string name;
    std::string contact;
    std::string skillArea;
    Volunteer* next;
    Volunteer(int i, std::string n, std::string c, std::string s) 
        : id(i), name(n), contact(c), skillArea(s), next(nullptr) {}
};

struct EmergencyRequest {
    int id;
    std::string location;
    std::string type;
    int urgencyLevel;
    EmergencyRequest* next;
    EmergencyRequest(int i, std::string l, std::string t, int u) 
        : id(i), location(l), type(t), urgencyLevel(u), next(nullptr) {}
};

struct Vehicle {
    int id;
    std::string type;
    std::string driverName;
    int capacity;
    bool available;
    Vehicle* next;
    Vehicle(int i, std::string t, std::string d, int c) 
        : id(i), type(t), driverName(d), capacity(c), available(true), next(nullptr) {}
};

void clearInput() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

// Static counters for generating unique IDs
static int nextSupplyId = 1;
static int nextVolunteerId = 1;
static int nextEmergencyId = 1;
static int nextVehicleId = 1;

enum class SupplyType {
    FOOD,
    MEDICAL,
    WATER,
    CLOTHING,
    SHELTER
};

enum class EmergencyType {
    MEDICAL,
    FOOD,
    RESCUE,
    SHELTER,
    EVACUATION
};

enum class UrgencyLevel {
    LOW = 1,
    MEDIUM,
    HIGH,
    CRITICAL,
    EMERGENCY
};

enum class VehicleType {
    AMBULANCE,
    TRUCK,
    VAN,
    HELICOPTER,
    BOAT
};

std::string getSupplyTypeString(SupplyType type) {
    switch (type) {
        case SupplyType::FOOD: return "Food";
        case SupplyType::MEDICAL: return "Medical";
        case SupplyType::WATER: return "Water";
        case SupplyType::CLOTHING: return "Clothing";
        case SupplyType::SHELTER: return "Shelter";
        default: return "Unknown";
    }
}

std::string getEmergencyTypeString(EmergencyType type) {
    switch (type) {
        case EmergencyType::MEDICAL: return "Medical";
        case EmergencyType::FOOD: return "Food";
        case EmergencyType::RESCUE: return "Rescue";
        case EmergencyType::SHELTER: return "Shelter";
        case EmergencyType::EVACUATION: return "Evacuation";
        default: return "Unknown";
    }
}

std::string getUrgencyLevelString(UrgencyLevel level) {
    switch (level) {
        case UrgencyLevel::LOW: return "Low";
        case UrgencyLevel::MEDIUM: return "Medium";
        case UrgencyLevel::HIGH: return "High";
        case UrgencyLevel::CRITICAL: return "Critical";
        case UrgencyLevel::EMERGENCY: return "Emergency";
        default: return "Unknown";
    }
}

std::string getVehicleTypeString(VehicleType type) {
    switch (type) {
        case VehicleType::AMBULANCE: return "Ambulance";
        case VehicleType::TRUCK: return "Truck";
        case VehicleType::VAN: return "Van";
        case VehicleType::HELICOPTER: return "Helicopter";
        case VehicleType::BOAT: return "Boat";
        default: return "Unknown";
    }
}

class SupplyManager { // [Stack Operations]
private:
    SupplyBox* top;
    int count;

public:
    SupplyManager() : top(nullptr), count(0) {}
    
    void packSupplyBox(int id, std::string type, int quantity, std::string description) { // [Push to Stack]
        SupplyBox* newBox = new SupplyBox(id, type, quantity, description);
        newBox->next = top;
        top = newBox;
        count++;
        
        std::cout << "\nSupply Box Added Successfully:\n"
                  << "ID: " << id << "\n"
                  << "Type: " << type << "\n"
                  << "Quantity: " << quantity << "\n"
                  << "Description: " << description << "\n";
    }
    
    bool sendSupplyPackage() { // [Pop from Stack]
        if (top == nullptr) {
            std::cout << "No supply boxes available.\n";
            return false;
        }
        SupplyBox* temp = top;
        top = top->next;
        std::cout << "Dispatched supply box #" << temp->id << " (" << temp->description << ")\n";
        delete temp;
        count--;
        return true;
    }
    
    void viewPackedSupplies() { // [Display Stack]
        std::cout << "\nCurrent Stack Status:\n"
                  << "• Packed Supplies: " << count << "\n"
                  << "• Dispatched Supplies: " << nextSupplyId - count - 1 << "\n";
    
        if (top == nullptr) {
            std::cout << "No supplies currently packed.\n";
            return;
        }
        
        std::cout << "\nPacked Supplies:\n";
        std::cout << "+---------+----------+----------+---------------------------+\n";
        std::cout << "| ID      | Type     | Quantity | Description               |\n";
        std::cout << "+---------+----------+----------+---------------------------+\n";
        
        SupplyBox* current = top;
        while (current != nullptr) {
            std::cout << "| " << std::left << std::setw(7) << current->id 
                     << " | " << std::setw(8) << current->type 
                     << " | " << std::setw(8) << current->quantity 
                     << " | " << std::setw(25) << current->description << " |\n";
            current = current->next;
        }
        std::cout << "+---------+----------+----------+---------------------------+\n";
    }
};

class VolunteerOfficer { // [Queue Operations]
private:
    Volunteer *front, *rear;
    int count;

public:
    VolunteerOfficer() : front(nullptr), rear(nullptr), count(0) {}
    
    void registerVolunteer(int id, std::string name, std::string contact, std::string skillArea) { // [Enqueue]
        Volunteer* newVolunteer = new Volunteer(id, name, contact, skillArea);
        if (rear == nullptr) {
            front = rear = newVolunteer;
        } else {
            rear->next = newVolunteer;
            rear = newVolunteer;
        }
        count++;
        
        std::cout << "\nVolunteer Registered Successfully:\n"
                  << "ID: " << id << "\n"
                  << "Name: " << name << "\n"
                  << "Contact: " << contact << "\n"
                  << "Skill Area: " << skillArea << "\n";
    }
    
    bool deployVolunteer() { // [Dequeue]
        if (front == nullptr) {
            std::cout << "No volunteers available.\n";
            return false;
        }
        Volunteer* temp = front;
        std::cout << "Deploying volunteer #" << temp->id << ": " << temp->name << "\n";
        front = front->next;
        if (front == nullptr) rear = nullptr;
        delete temp;
        count--;
        return true;
    }
    
    void viewRegisteredVolunteers() { // [Display Queue]
        int deployedCount = nextVolunteerId - count - 1;
        if (deployedCount < 0) deployedCount = 0;
        
        std::cout << "\nCurrent Queue Status:\n"
                  << "• Registered Volunteers: " << count << "\n"
                  << "• Deployed Volunteers: " << deployedCount << "\n";
    
        if (front == nullptr) {
            std::cout << "No volunteers registered.\n";
            return;
        }
        
        std::cout << "\nRegistered Volunteers:\n";
        std::cout << "+-----+----------------------+------------------+------------------+\n";
        std::cout << "| ID  | Name                 | Contact          | Skills           |\n";
        std::cout << "+-----+----------------------+------------------+------------------+\n";
        
        Volunteer* current = front;
        while (current != nullptr) {
            std::cout << "| " << std::left << std::setw(3) << current->id 
                     << " | " << std::setw(20) << current->name 
                     << " | " << std::setw(16) << current->contact 
                     << " | " << std::setw(16) << current->skillArea << " |\n";
            current = current->next;
        }
        std::cout << "+-----+----------------------+------------------+------------------+\n";
    }
};

class EmergencyCoordinator { // [Priority Queue Operations]
private:
    EmergencyRequest* head;
    int count;

public:
    EmergencyCoordinator() : head(nullptr), count(0) {}
    
    void logEmergencyRequest(int id, std::string location, std::string type, int urgencyLevel) { // [Priority Insert]
        EmergencyRequest* newRequest = new EmergencyRequest(id, location, type, urgencyLevel);
        if (head == nullptr || urgencyLevel > head->urgencyLevel) {
            newRequest->next = head;
            head = newRequest;
        } else {
            EmergencyRequest* current = head;
            while (current->next != nullptr && current->next->urgencyLevel >= urgencyLevel) {
                current = current->next;
            }
            newRequest->next = current->next;
            current->next = newRequest;
        }
        count++;
        
        std::cout << "\nEmergency Request Logged Successfully:\n"
                  << "ID: " << id << "\n"
                  << "Location: " << location << "\n"
                  << "Type: " << type << "\n"
                  << "Urgency Level: " << urgencyLevel << "\n";
    }
    
    bool processMostCriticalRequest() { // [Extract Max Priority]
        if (head == nullptr) {
            std::cout << "No pending emergency requests.\n";
            return false;
        }
        EmergencyRequest* temp = head;
        head = head->next;
        std::cout << "Processing request #" << temp->id << " (Urgency: " << temp->urgencyLevel << ")\n";
        delete temp;
        count--;
        return true;
    }
    
    void viewPendingRequests() { // [Display Priority Queue]
        std::cout << "\nCurrent Priority Queue Status:\n"
                  << "• Pending Requests: " << count << "\n"
                  << "• Processed Requests: " << nextEmergencyId - count - 1 << "\n";
    
        if (head == nullptr) {
            std::cout << "No pending requests.\n";
            return;
        }
        
        std::cout << "\nPending Emergency Requests:\n";
        std::cout << "+-----+------------------+------------+------------------+\n";
        std::cout << "| ID  | Location         | Type       | Urgency          |\n";
        std::cout << "+-----+------------------+------------+------------------+\n";
        
        EmergencyRequest* current = head;
        while (current != nullptr) {
            std::string urgencyName;
            switch (current->urgencyLevel) {
                case 1: urgencyName = "Low"; break;
                case 2: urgencyName = "Medium"; break;
                case 3: urgencyName = "High"; break;
                case 4: urgencyName = "Critical"; break;
                case 5: urgencyName = "Emergency"; break;
                default: urgencyName = "Unknown";
            }
            
            std::cout << "| " << std::left << std::setw(3) << current->id 
                     << " | " << std::setw(16) << current->location 
                     << " | " << std::setw(10) << current->type 
                     << " | " << std::setw(16) << (std::to_string(current->urgencyLevel) + " (" + urgencyName + ")") << " |\n";
            current = current->next;
        }
        std::cout << "+-----+------------------+------------+------------------+\n";
    }
};

class TransportScheduler { // [Circular Linked List Operations]
private:
    Vehicle* head;
    int capacity;
    int size;
    int rotationCount;

public:
    TransportScheduler(int cap) : head(nullptr), capacity(cap), size(0), rotationCount(0) {}
    
    void addVehicle(int id, std::string type, std::string driverName, int capacity) { // [Circular Insert]
        if (size >= this->capacity) {
            std::cout << "Vehicle fleet is at maximum capacity.\n";
            return;
        }
        Vehicle* newVehicle = new Vehicle(id, type, driverName, capacity);
        if (head == nullptr) {
            head = newVehicle;
            head->next = head;
        } else {
            Vehicle* current = head;
            while (current->next != head) {
                current = current->next;
            }
            current->next = newVehicle;
            newVehicle->next = head;
        }
        size++;
        
        std::cout << "\nVehicle Added Successfully:\n"
                  << "ID: " << id << "\n"
                  << "Type: " << type << "\n"
                  << "Driver: " << driverName << "\n"
                  << "Capacity: " << capacity << " kg\n";
    }
    
    void rotateVehicleShift() { // [Circular Rotation/Traversal]
        if (head == nullptr) {
            std::cout << "No vehicles in schedule.\n";
            return;
        }
        head = head->next;
        rotationCount++;
        std::cout << "Vehicle rotation completed.\n";
    }
    
    void displayVehicleSchedule() { // [Display Circular List]
        int availableSlots = capacity - size;
        
        std::cout << "\nCurrent Circular List Status:\n"
                  << "• Active Vehicles: " << size << "\n"
                  << "• Available Slots: " << availableSlots << "\n";
    
        if (head == nullptr) {
            std::cout << "No vehicles in schedule.\n";
            return;
        }
        
        std::cout << "\nVehicle Schedule:\n";
        std::cout << "+-----+------------+----------------------+----------+------------+----------+\n";
        std::cout << "| ID  | Type       | Driver               | Capacity | Status     | Active   |\n";
        std::cout << "+-----+------------+----------------------+----------+------------+----------+\n";
        
        Vehicle* current = head;
        do {
            std::cout << "| " << std::left << std::setw(3) << current->id 
                     << " | " << std::setw(10) << current->type 
                     << " | " << std::setw(20) << current->driverName
                     << " | " << std::setw(8) << (std::to_string(current->capacity) + " kg")
                     << " | " << std::setw(10) << (current->available ? "Available" : "In Use")
                     << " | " << std::setw(8) << (current == head ? "YES" : "NO") << " |\n";
            current = current->next;
        } while (current != head);
        std::cout << "+-----+------------+----------------------+----------+------------+----------+\n";
    }
};

class DisasterReliefSystem {
private:
    SupplyManager supplies;
    VolunteerOfficer volunteers;
    EmergencyCoordinator emergency;
    TransportScheduler transport;

public:
    DisasterReliefSystem() : transport(10) {}

    void showSupplyMenu() { // [Stack Operations Menu]
        while (true) {
            std::cout << "\n=== Supply Base Management ===\n"
                     << "1. Pack Supply Box (Push to Stack)\n"
                     << "2. Send Supply Package (Pop from Stack)\n"
                     << "3. View Packed Supplies (Display Stack)\n"
                     << "4. Return to Main Menu\n"
                     << "Choice: ";
            
            int choice;
            std::cin >> choice;
            clearInput();

            switch (choice) {
                case 1: { // [Push to Stack]
                    std::cout << "\nSelect Supply Type:\n"
                             << "1. Food\n"
                             << "2. Medical\n"
                             << "3. Water\n"
                             << "4. Clothing\n"
                             << "5. Shelter\n"
                             << "Choice: ";
                    
                    int typeChoice;
                    std::cin >> typeChoice;
                    clearInput();

                    SupplyType selectedType;
                    switch (typeChoice) {
                        case 1: selectedType = SupplyType::FOOD; break;
                        case 2: selectedType = SupplyType::MEDICAL; break;
                        case 3: selectedType = SupplyType::WATER; break;
                        case 4: selectedType = SupplyType::CLOTHING; break;
                        case 5: selectedType = SupplyType::SHELTER; break;
                        default:
                            std::cout << "Invalid type selection!\n";
                            continue;
                    }

                    int quantity;
                    std::cout << "Enter Quantity: ";
                    std::cin >> quantity;
                    clearInput();
                    
                    std::string description;
                    std::cout << "Enter Description: ";
                    getline(cin, description);
                    
                    supplies.packSupplyBox(nextSupplyId++, getSupplyTypeString(selectedType), quantity, description);
                    break;
                }
                case 2: // [Pop from Stack]
                    supplies.sendSupplyPackage();
                    break;
                case 3: // [Display Stack]
                    supplies.viewPackedSupplies();
                    break;
                case 4:
                    return;
                default:
                    std::cout << "Invalid choice!\n";
            }
        }
    }

    void showVolunteerMenu() { // [Queue Operations Menu]
        while (true) {
            std::cout << "\n=== Volunteer Operations ===\n"
                     << "1. Register Volunteer (Enqueue)\n"
                     << "2. Deploy Volunteer to Field (Dequeue)\n"
                     << "3. View Registered Volunteers (Display Queue)\n"
                     << "4. Return to Main Menu\n"
                     << "Choice: ";
            
            int choice;
            std::cin >> choice;
            clearInput();

            switch (choice) {
                case 1: { // [Enqueue]
                    std::string name, contact;
                    std::cout << "Enter Name: ";
                    getline(cin, name);
                    std::cout << "Enter Contact: ";
                    getline(cin, contact);
                    
                    std::cout << "\nSelect Skill Area:\n"
                             << "1. Medical\n"
                             << "2. Logistics\n"
                             << "3. Rescue\n"
                             << "4. Communications\n"
                             << "5. Counseling\n"
                             << "Choice: ";

                    int skillChoice;
                    std::cin >> skillChoice;
                    clearInput();

                    string skillArea;
                    switch (skillChoice) {
                        case 1: skillArea = "Medical"; break;
                        case 2: skillArea = "Logistics"; break;
                        case 3: skillArea = "Rescue"; break;
                        case 4: skillArea = "Communications"; break;
                        case 5: skillArea = "Counseling"; break;
                        default:
                            std::cout << "Invalid skill selection!\n";
                            continue;
                    }

                    volunteers.registerVolunteer(nextVolunteerId++, name, contact, skillArea);
                    break;
                }
                case 2: // [Dequeue]
                    volunteers.deployVolunteer();
                    break;
                case 3: // [Display Queue]
                    volunteers.viewRegisteredVolunteers();
                    break;
                case 4:
                    return;
                default:
                    std::cout << "Invalid choice!\n";
            }
        }
    }

    void showEmergencyMenu() { // [Priority Queue Operations Menu]
        while (true) {
            std::cout << "\n=== Emergency Request Management ===\n"
                     << "1. Log Emergency Request (Priority Insert)\n"
                     << "2. Process Most Critical Request (Extract Max Priority)\n"
                     << "3. View Pending Requests (Display Priority Queue)\n"
                     << "4. Return to Main Menu\n"
                     << "Choice: ";
            
            int choice;
            std::cin >> choice;
            clearInput();

            switch (choice) {
                case 1: { // [Priority Insert]
                    string location;
                    std::cout << "Enter location: ";
                    getline(cin, location);

                    std::cout << "\nRequest Types:\n"
                             << "1. Medical\n"
                             << "2. Food\n"
                             << "3. Rescue\n"
                             << "4. Shelter\n"
                             << "5. Evacuation\n"
                             << "Enter request type (1-5): ";
                    
                    int typeChoice;
                    std::cin >> typeChoice;
                    clearInput();

                    EmergencyType selectedType;
                    switch (typeChoice) {
                        case 1: selectedType = EmergencyType::MEDICAL; break;
                        case 2: selectedType = EmergencyType::FOOD; break;
                        case 3: selectedType = EmergencyType::RESCUE; break;
                        case 4: selectedType = EmergencyType::SHELTER; break;
                        case 5: selectedType = EmergencyType::EVACUATION; break;
                        default:
                            std::cout << "Invalid type selection!\n";
                            continue;
                    }

                    std::cout << "\nUrgency Levels:\n"
                             << "1 (Low)\n"
                             << "2 (Medium)\n"
                             << "3 (High)\n"
                             << "4 (Critical)\n"
                             << "5 (Emergency)\n"
                             << "Enter urgency level (1-5): ";
                    
                    int urgencyLevel;
                    std::cin >> urgencyLevel;
                    if (urgencyLevel < 1 || urgencyLevel > 5) {
                        std::cout << "Invalid urgency level!\n";
                        continue;
                    }

                    emergency.logEmergencyRequest(nextEmergencyId++, 
                                               location, 
                                               getEmergencyTypeString(selectedType), 
                                               urgencyLevel);
                    break;
                }
                case 2: // [Extract Max Priority]
                    emergency.processMostCriticalRequest();
                    break;
                case 3: // [Display Priority Queue]
                    emergency.viewPendingRequests();
                    break;
                case 4:
                    return;
                default:
                    std::cout << "Invalid choice!\n";
            }
        }
    }

    void showTransportMenu() { // [Circular Linked List Operations Menu]
        while (true) {
            std::cout << "\n=== Transport Scheduling ===\n"
                     << "1. Add Vehicle to Schedule (Circular Insert)\n"
                     << "2. Rotate Vehicle Shift (Circular Rotation)\n"
                     << "3. Display Vehicle Schedule (Display Circular List)\n"
                     << "4. Return to Main Menu\n"
                     << "Choice: ";
            
            int choice;
            std::cin >> choice;
            clearInput();

            switch (choice) {
                case 1: { // [Circular Insert]
                    std::cout << "\nSelect Vehicle Type:\n"
                             << "1. Ambulance\n"
                             << "2. Truck\n"
                             << "3. Van\n"
                             << "4. Helicopter\n"
                             << "5. Boat\n"
                             << "Choice: ";
        
                    int typeChoice;
                    std::cin >> typeChoice;
                    clearInput();

                    VehicleType selectedType;
                    switch (typeChoice) {
                        case 1: selectedType = VehicleType::AMBULANCE; break;
                        case 2: selectedType = VehicleType::TRUCK; break;
                        case 3: selectedType = VehicleType::VAN; break;
                        case 4: selectedType = VehicleType::HELICOPTER; break;
                        case 5: selectedType = VehicleType::BOAT; break;
                        default:
                            std::cout << "Invalid type selection!\n";
                            continue;
                    }

                    string driverName;
                    int capacity;
        
                    std::cout << "Enter Driver Name: ";
                    getline(cin, driverName);
                    std::cout << "Enter Vehicle Capacity (kg): ";
                    std::cin >> capacity;

                    transport.addVehicle(nextVehicleId++, 
                                       getVehicleTypeString(selectedType),
                                       driverName,
                                       capacity);
                    break;
                }
                case 2: // [Circular Rotation]
                    transport.rotateVehicleShift();
                    break;
                case 3: // [Display Circular List]
                    transport.displayVehicleSchedule();
                    break;
                case 4:
                    return;
                default:
                    std::cout << "Invalid choice!\n";
            }
        }
    }

    void run() {
        while (true) {
            std::cout << "\n=== Welcome to Disaster Relief Logistics Management System! ===\n"
                     << "1. Supply Base Manager (Stack Operations)\n"
                     << "2. Volunteer Operations Officer (Queue Operations)\n"
                     << "3. Emergency Request Coordinator (Priority Queue Operations)\n"
                     << "4. Transport Unit Scheduler (Circular Linked List Operations)\n"
                     << "0. Exit\n"
                     << "Enter your choice: ";
            
            int choice;
            std::cin >> choice;
            clearInput();

            switch (choice) {
                case 1: // [Stack Operations]
                    showSupplyMenu();
                    break;
                case 2: // [Queue Operations]
                    showVolunteerMenu();
                    break;
                case 3: // [Priority Queue Operations]
                    showEmergencyMenu();
                    break;
                case 4: // [Circular Linked List Operations]
                    showTransportMenu();
                    break;
                case 0:
                    std::cout << "Thank you for choosing our system...\n";
                    return;
                default:
                    std::cout << "Invalid choice!\n";
            }
        }
    }
};

int main() {
    DisasterReliefSystem system;
    system.run();
    return 0;
}