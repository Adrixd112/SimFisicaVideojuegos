#pragma once
#include "ForceGenerator.h"
#include <vector>

class	GenericBetterParticle;
class SingleUpdateForceGenerator
{
private:
	bool active;
protected:

	std::vector<int> particleIDs;
public:
	SingleUpdateForceGenerator():active(true) {};
	SingleUpdateForceGenerator(int particleIDsSize):active(true), particleIDs(particleIDsSize,-1){};

	std::vector<int>& getParticleIDs() { return particleIDs; }

	virtual void update(double dt) {};
	virtual void addForces(GenericBetterParticle** particleArray) = 0;

	bool canCalculateForces(GenericBetterParticle** particleArray) const;


	void setActive(bool active) {
		this->active = active;
	}

	bool getActive() {
		return active;
	}

};

