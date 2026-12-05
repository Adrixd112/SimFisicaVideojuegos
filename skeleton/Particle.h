#pragma once
#include "RenderUtils.hpp"
#include "Vector3D.h"
class Particle
{
	friend class Scene;

private:
	bool hasStartedMoving;
	void (Particle::* integrateFunc)(double,const Vector3D&);

	Vector3D p0;
	Vector3D f;

	double w; // 1/m
	Vector3D v;
	double damping;

	physx::PxTransform transform;

protected:

	RenderItemP* renderItem;
public:

	

	void SetPosition(const Vector3D& p,bool setHasStartedMoving = false) {
		p0 = p;
		transform.p = p;
		hasStartedMoving = hasStartedMoving && !setHasStartedMoving;
	}
	Vector3D GetPosition() const {
		return transform.p;
	}
	Vector3D GetP0() const {
		return p0;
	}

	void setForce(const Vector3D& force) { f = force; }
	void addForce(const Vector3D& force) { f += force; }
	Vector3D getForce() { return f; }
	Vector3D& Vel() { return v; }
	void setMass(const double& m) { setW(1 / m); }
	void setW(const double& w) { this->w = w; }
	double getMass() { return 1 / w; }
	double getW() { return w; }
	void setDamping(const double& damping) { this->damping = damping; }
	double getDamping() { return damping; }


	void setIntegrateEuler() { integrateFunc = &Particle::eulerIntegrate; }
	void setIntegrateSemiEuler() { integrateFunc = &Particle::semiEulerIntegrate; }
	void setIntegrateVerlet() { integrateFunc = &Particle::verletIntegrate; }


	virtual void SetRenderItem(const RenderItem* rip);
	virtual void SetRenderItemPrefab(const RenderItem* ri);
	virtual void SetRenderItemPrefab(const RenderItem_Prefab& ri);

	virtual RenderItem* GetRenderItem() const { return renderItem; }


protected:

	Particle(): renderItem(nullptr) {};
	Particle(const Particle& other);
	Particle(const Vector3D& pos, const Vector3D& v = {0,0,0},  double damping = 0.97, double w = 1, RenderItemP* renderItem = nullptr, bool hasRenderItem = true);
	Particle(const Vector3D& pos, double damping, const Vector3D& v = Vector3D::Zero);
	Particle(double w, const Vector3D& pos, const Vector3D& v = Vector3D::Zero,  double damping = 0.97);
	Particle& operator=(const Particle& other);
	~Particle();

	virtual void Integrate(double dt);

	void eulerIntegrate(double dt, const Vector3D&a);
	void semiEulerIntegrate(double dt, const Vector3D&a);
	void verletIntegrate(double dt, const Vector3D&a);
};

