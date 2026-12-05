#pragma once
#include "SingleUpdateForceGenerator.h"
class SpringForceGenerator : public SingleUpdateForceGenerator
{
private:
	double k;
	double resting_length;

public:
	SpringForceGenerator(double k, double resting_length, int particle1ID, int particle2ID) :k(k), resting_length(resting_length), SingleUpdateForceGenerator(2) { particleIDs[0] = particle1ID; particleIDs[1] = particle2ID; };
	virtual ~SpringForceGenerator() {}
	virtual void addForces(GenericBetterParticle** particleArray) override;

	void setK(double k) { this->k = k; }

};

