#pragma once

class Submarine {
private:
	int row = 0;
	int column = 4;
	int oxygen = 50;
	int maxOxygen = 50;
	int strength = 0;
	int cameraRange = 5; // max camera range is 10
	int totalEarnings = 0;
public:
	// Getters and Setters
	int getRow() const;
	void setRow(int newRow);
	int getColumn() const;
	void setColumn(int newColumn);
	int getOxygen() const;
	void setOxygen(int newOxygen);
	int getMaxOxygen() const;
	void setMaxOxygen(int newMaxOxygen);
	int getStrength() const;
	void setStrength(int newStrength);
	int getCameraRange() const;
	void setCameraRange(int newCameraRange);
	int getTotalEarnings() const;
	void setTotalEarnings(int newTotalEarnings);
	
	// Movement
	void moveUp();
	void moveDown();
	void moveRight();
	void moveLeft();
};