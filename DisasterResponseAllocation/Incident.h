#pragma once

#include <string>
using namespace std;

class Incident
{
private:

	// Variables
	int id;
	string location;
	int fatalities;
	int injuries;
	int monetaryDamage;
	string eventType;
	double priorityScore;

	// Calculate priority score based on fatalities, injuries, monatary damage, and event type.
	void calculatePriorityScore();

public:
	
	// Constructor
	Incident(int id, string eventType, string location, int fatalities, int injuries, int monetaryDamage);
	
	// Getters
	int getId() const;
	string getLocation() const;
	int getFatalities() const;
	int getInjuries() const;
	int getMonetaryDamage() const;
	double getPriorityScore() const;
	string getEventType() const;
	
	// Setters
	void setLocation(string location);
	void setFatalities(int fatalities);
	void setInjuries(int injuries);
	void setMonetaryDamage(int monetaryDamage);
	void setEventType(string eventType);
};