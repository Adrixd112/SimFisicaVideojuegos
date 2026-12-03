#pragma once
#include "ForceGenerator.h"
class SpringForceGenerator : public ForceGenerator
{
private:
	double k;
	double resting_length;
	Particle* baseParticle;
public:
	SpringForceGenerator(double k, double resting_length, Particle* baseParticle) :k(k),resting_length(resting_length),baseParticle(baseParticle){};
	virtual ~SpringForceGenerator() {}
	void setK(double k) { this->k = k; }
	virtual Vector3D CalculateForce(Particle* p);
};

