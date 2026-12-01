#include "Incident.h"
#include <unordered_map>

// Constructor
Incident::Incident(int id, string eventType, string location, int fatalities, int injuries, int monetaryDamage)
{
	// Initialize variables
	this->id = id;
	this->eventType = eventType;
	this->location = location;
	this->fatalities = fatalities;
	this->injuries = injuries;
	this->monetaryDamage = monetaryDamage;
	this->eventType = eventType;
	
	calculatePriorityScore();
}

// Getters
int Incident::getId() const
{
	return id;
}

string Incident::getEventType() const
{
	return eventType;
}

string Incident::getLocation() const
{
	return location;
}

int Incident::getFatalities() const
{
	return fatalities;
}

int Incident::getInjuries() const
{
	return injuries;
}

int Incident::getMonetaryDamage() const
{
	return monetaryDamage;
}

double Incident::getPriorityScore() const
{
	return priorityScore;
}

// Setters
void Incident::setEventType(string eventType)
{
	this->eventType = eventType;
}

void Incident::setLocation(string location)
{
	this->location = location;
}

void Incident::setFatalities(int fatalities)
{
	this->fatalities = fatalities;
}

void Incident::setInjuries(int injuries)
{
	this->injuries = injuries;
}

void Incident::setMonetaryDamage(int monetaryDamage)
{
	this->monetaryDamage = monetaryDamage;
}

// Calculate priority score based on fatalities, injuries, monatary damage, and event type.
void Incident::calculatePriorityScore()
{
	// Map of event types to their corresponding weights
	static const unordered_map<string, int> eventWeights = {
	{ "Astronomical Low Tide", 5 },{ "Avalanche", 45 },{ "Blizzard", 30 },
	{ "Coastal Flood", 30 },{ "Cold/Wind Chill", 15 },{ "Debris Flow", 40 },
	{ "Dense Fog", 5 },{ "Dense Smoke", 10 },{ "Drought", 15 },{ "Dust Devil", 5 },
	{ "Dust Storm", 20 },{ "Excessive Heat", 35 },{ "Extreme Cold/Wind Chill", 35 },
	{ "Flash Flood", 45 },{ "Flood", 30 },{ "Freezing Fog", 10 },{ "Frost/Freeze", 5 },
	{ "Funnel Cloud", 15 },{ "Hail", 10 },{ "Heat", 20 },{ "Heavy Rain", 15 },{ "Heavy Snow", 20 },
	{ "High Surf", 15 },{ "High Wind", 20 },{ "Hurricane (Typhoon)", 50 },{ "Ice Storm", 30 },
	{ "Lake-Effect Snow", 20 },{ "Lakeshore Flood", 25 },{ "Lightning", 25 },{ "Marine Hail", 10 },
	{ "Marine High Wind", 20 },{ "Marine Hurricane/Typhoon", 50 },{ "Marine Strong Wind", 15 },
	{ "Marine Thunderstorm Wind", 20 },{ "Marine Tropical Depression", 15 },{ "Marine Tropical Storm", 35 },
	{ "Rip Current", 35 },{ "Seiche", 20 },{ "Sleet", 5 },{ "Sneakerwave", 30 },
	{ "Storm Surge/Tide", 45 },{ "Strong Wind", 15 },{ "Thunderstorm Wind", 20 },
	{ "Tornado", 50 },{ "Tropical Depression", 15 },{ "Tropical Storm", 35 },
	{ "Waterspout", 20 },{ "Wildfire", 45 },{ "Winter Storm", 25 },{ "Winter Weather", 15 },{ "", 0 }
	};

	// Calculate score with formula below
	this->priorityScore = (fatalities * 100.0) + (injuries * 25.0) + (monetaryDamage / 50000.0) + eventWeights.at(eventType);
}