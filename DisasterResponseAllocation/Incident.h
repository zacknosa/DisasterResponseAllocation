#pragma once

#include <string>
using namespace std;

class Incident
{
private:

	// Variables
	int id;
	string eventType;
	string location;
	int fatalities;
	int injuries;
	int severity;
	double priorityScore;
	string status;

public:
	
	// Constructor
	Incident(int id, string eventType, string location, int fatalities, int injuries, int severity);
	
	// Getters
	int getId() const;
	string getEventType() const;
	string getLocation() const;
	int getFatalities() const;
	int getInjuries() const;
	int getSeverity() const;
	double getPriorityScore() const;
	string getStatus() const;
	
	// Setters
	void setId(int id);
	void setEventType(string eventType);
	void setLocation(string location);
	void setFatalities(int fatalities);
	void setInjuries(int injuries);
	void setSeverity(int severity);
	void setPriorityScore(double priorityScore);
	void setStatus(string status);

	// Calculate priority score based on severity, fatalities, and injuries
	void calculatePriorityScore();
};