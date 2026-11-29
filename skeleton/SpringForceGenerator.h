#pragma once
#include "ForceGenerator.h"
class SpringForceGenerator : public ForceGenerator
{
private:
	double k;
	double resting_length;
	Particle* p;
public:
	SpringForceGenerator(double k, double resting_length, Particle* p);
	void setK(double k) { this->k = k; }
	virtual Vector3D CalculateForce(Particle* p);
};

