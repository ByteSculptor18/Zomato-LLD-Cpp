#ifndef DELIVERY_AGENT_H
#define DELIVERY_AGENT_H

#include <string>
#include <utility> // For std::pair

using namespace std;

enum class AgentStatus {
    AVAILABLE,
    BUSY,
    OFFLINE
};

class DeliveryAgent {
private:
    string id;
    string name;
    AgentStatus status;
    pair<double, double> location; // Latitude, Longitude

public:
    DeliveryAgent(string id, string name, pair<double, double> loc) 
        : id(id), name(name), status(AgentStatus::AVAILABLE), location(loc) {}

    // Getters
    string getId() const { return id; }
    string getName() const { return name; }
    AgentStatus getStatus() const { return status; }
    pair<double, double> getLocation() const { return location; }

    // Setters
    void setStatus(AgentStatus s) { status = s; }
    void setLocation(pair<double, double> loc) { location = loc; }
};

#endif // DELIVERY_AGENT_H