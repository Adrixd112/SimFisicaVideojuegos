#include "SingleUpdateForceGenerator.h"

bool SingleUpdateForceGenerator::canCalculateForces(GenericBetterParticle** particleArray) const
{
	int i = 0; bool failed = false;
	while (i < particleIDs.size() && !failed) {
		failed = !particleArray[particleIDs[i]];
		i++;
	}
	return !failed;
}
