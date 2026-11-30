#include "Incident.h"

// Constructor
Incident::Incident(int id, string eventType, string location, int fatalities, int injuries, int severity)
{
	// Initialize variables
	this->id = id;
	this->eventType = eventType;
	this->location = location;
	this->fatalities = fatalities;
	this->injuries = injuries;
	this->severity = severity;
	
	
	calculatePriorityScore();
	this -> status = "Pending";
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

int Incident::getSeverity() const
{
	return severity;
}

double Incident::getPriorityScore() const
{
	return priorityScore;
}

string Incident::getStatus() const
{
	return status;
}

// Setters
void Incident::setId(int id)
{
	this->id = id;
}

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

void Incident::setSeverity(int severity)
{
	this->severity = severity;
}

void Incident::setPriorityScore(double priorityScore)
{
	this->priorityScore = priorityScore;
}

void Incident::setStatus(string status)
{
	this->status = status;
}

// Calculate priority score based on severity, fatalities, and injuries
void Incident::calculatePriorityScore()
{
	// Formula = (severity * 1) + (fatalities * 10) + (injuries * 5)
	priorityScore = (severity * 1) + (fatalities * 10) + (injuries * 5);
}