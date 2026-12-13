#include "Submarine.hpp"

// row getter/setter
int Submarine::getRow() const { 
	return row; 
}
void Submarine::setRow(int newRow) {
	row = newRow; 
}

// column getter/setter
int Submarine::getColumn() const {
	return column; 
}
void Submarine::setColumn(int newColumn) {
	column = newColumn; 
}

// oxygen getter/setter
int Submarine::getOxygen() const {
	return oxygen; 
}
void Submarine::setOxygen(int newOxygen) {
	oxygen = newOxygen; 
}

// max oxygen getter/setter
int Submarine::getMaxOxygen() const {
	return maxOxygen;
}
void Submarine::setMaxOxygen(int newMaxOxygen) {
	maxOxygen = newMaxOxygen;
}

// strength getter/setter
int Submarine::getStrength() const {
	return strength;
}
void Submarine::setStrength(int newStrength) {
	strength = newStrength;
}

// camera range getter/setter
int Submarine::getCameraRange() const {
	return cameraRange;
}
void Submarine::setCameraRange(int newCameraRange) {
	cameraRange = newCameraRange;
}

// total earnings getter/setter
int Submarine::getTotalEarnings() const {
	return totalEarnings;
}
void Submarine::setTotalEarnings(int newTotalEarnings) {
	totalEarnings = newTotalEarnings;
}

// submarine movement
void Submarine::moveUp() {
	row--;
}
void Submarine::moveDown() {
	row++;
}
void Submarine::moveRight() {
	column++;
}
void Submarine::moveLeft() {
	column--;
}