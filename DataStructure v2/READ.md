# Disaster Relief Logistics Management System - User Guide

## Overview
This system manages disaster relief operations through four main components, each utilizing different data structures and methods to handle specific roles in emergency response.

---

## 1. Supply Base Management (Stack Implementation)

### Role: **Supply Manager**
Handles supply inventory using a **Stack (LIFO - Last In, First Out)** approach for efficient supply box management.

### Available Methods:

#### `packSupplyBox()`
- **Purpose**       : Add new supply boxes to the inventory
- **Data Structure**: Stack (adds to top)
- **Process**       : 
  1. Select supply type (Food, Medical, Water, Clothing, Shelter)
  2. Enter quantity
  3. Automatically assigns unique ID
  4. Pushes box to top of stack

#### `sendSupplyPackage()`
- **Purpose**       : Dispatch the most recently packed supply box
- **Data Structure**: Stack (removes from top)
- **Process**       : 
  1. Pops the top supply box from stack
  2. Displays dispatched box information
  3. Updates inventory count

#### `viewPackedSupplies()`
- **Purpose**       : Display current inventory status
- **Shows**         :
  - Total packed supplies (current stack size)
  - Total dispatched supplies (historical count)
  - Detailed list of all packed supplies (from top to bottom)

### Key Characteristics:
- **LIFO Principle**: Last packed box is first to be dispatched
- **Efficient**     : Quick access to most recent supplies
- **Suitable for**  : Perishable items or time-sensitive supplies

---

## 2. Volunteer Operations (Queue Implementation)

### Role: **Volunteer Officer**
Manages volunteer deployment using a **Queue (FIFO - First In, First Out)** system for fair volunteer assignment.

### Available Methods:

#### `registerVolunteer()`
- **Purpose**       : Register new volunteers into the system
- **Data Structure**: Queue (adds to rear)
- **Process**       :
  1. Enter volunteer name and contact information
  2. Select skill area (Medical, Logistics, Rescue, Communications, Counseling)
  3. Adds volunteer to rear of queue

#### `deployVolunteer()`
- **Purpose**       : Deploy the volunteer who has been waiting longest
- **Data Structure**: Queue (removes from front)
- **Process**       :
  1. Removes volunteer from front of queue
  2. Displays deployed volunteer information
  3. Updates volunteer counts

#### `viewRegisteredVolunteers()`
- **Purpose**       : Display current volunteer status
- **Shows**         :
  - Total registered volunteers (current queue size)
  - Total deployed volunteers (ensures no negative values)
  - Detailed list of all waiting volunteers (from front to rear)

### Key Characteristics:
- **FIFO Principle**: First registered volunteer is first to be deployed
- **Fair System**   : Ensures equitable volunteer deployment
- **Suitable for**  : Managing volunteer shifts and fair workload distribution

---

## 3. Emergency Request Management (Priority Queue Implementation)

### Role: **Emergency Coordinator**
Handles emergency requests using a **Priority Queue** based on urgency levels for critical response management.

### Available Methods:

#### `logEmergencyRequest()`
- **Purpose**       : Log new emergency requests with priority ordering
- **Data Structure**: Priority Queue (sorted by urgency level)
- **Process**       :
  1. Enter emergency location
  2. Select request type (Medical, Food, Rescue, Shelter, Evacuation)
  3. Set urgency level (1-Low to 5-Emergency)
  4. Automatically inserts request in correct priority position

#### `processMostCriticalRequest()`
- **Purpose**       : Handle the highest priority emergency request
- **Data Structure**: Priority Queue (removes highest priority)
- **Process**       :
  1. Removes request with highest urgency level
  2. Displays processed request information
  3. Updates pending request count

#### `viewPendingRequests()`
- **Purpose**       : Display current emergency status
- **Shows**         :
  - Total pending requests (current queue size)
  - Total processed requests (historical count)
  - Detailed list of all pending requests (sorted by priority)

### Key Characteristics:
- **Priority-Based**: Higher urgency requests are processed first
- **Life-Saving**   : Critical emergencies get immediate attention
- **Suitable for**  : Triage situations and emergency response coordination

---

## 4. Transport Scheduling (Circular Linked List Implementation)

### Role: **Transport Scheduler**
Manages vehicle fleet using a **Circular Linked List** for continuous rotation and scheduling.

### Available Methods:

#### `addVehicle()`
- **Purpose**       : Add new vehicles to the fleet rotation
- **Data Structure**: Circular Linked List
- **Process**       :
  1. Select vehicle type (Ambulance, Truck, Van, Helicopter, Boat)
  2. Enter driver name and vehicle capacity
  3. Automatically assigns unique ID
  4. Inserts vehicle into circular rotation

#### `rotateVehicleShift()`
- **Purpose**       : Rotate to the next vehicle in the schedule
- **Data Structure**: Circular Linked List (moves head pointer)
- **Process**       :
  1. Moves current active vehicle to next in rotation
  2. Increments rotation counter
  3. Updates available slots count

#### `displayVehicleSchedule()`
- **Purpose**       : Display current fleet status
- **Shows**         :
  - Total active vehicles (current list size)
  - Available slots (increases by 1 with each rotation)
  - Detailed list of all vehicles with current active vehicle marked
  - Vehicle status (Available/In Use)

### Key Characteristics:
- **Continuous Rotation**   : No end to the vehicle schedule
- **Equal Distribution**    : All vehicles get fair rotation time
- **Suitable for**          : 24/7 operations and continuous service scheduling

---

## Data Structure Summary

| Component              |Data Structure        | Key Operation   | Primary Benefit                 |
|------------------------|----------------------|-----------------|---------------------------------|
| Supply Management      | Stack (LIFO)         | Pack/Send       | Quick access to recent supplies |
| Volunteer Operations   | Queue (FIFO)         | Register/Deploy | Fair volunteer deployment       |
| Emergency Coordination | Priority Queue       | Log/Process     | Critical requests handled first |
| Transport Scheduling   | Circular Linked List | Add/Rotate      | Continuous vehicle rotation     |

---

## System Flow

1. **Emergency Request**    → Logged with priority
2. **Volunteer Deployment** → Assigned based on waiting time
3. **Supply Distribution**  → Most recent supplies dispatched first
4. **Vehicle Assignment**   → Continuous rotation ensures availability

This system ensures efficient disaster relief operations through appropriate data structure selection for each specific role and requirement.