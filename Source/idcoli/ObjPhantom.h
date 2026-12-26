#pragma once

#include "idcoli.h"

#include "ObjBase.h"

MM_NAMESPACE(idcoli)

class ObjPhantom : public idcoli::ObjBase
{
public:
	explicit ObjPhantom(idcoli::Tree* InTree);
	virtual ~ObjPhantom() override;
	virtual void Update() override;
	void CreateSphere(float InRadius);
	void CreateCapsule(float InHeight, float InRadius);
	void CreateBox(const mm::Vec3& InSize);
	void CreateCharacter(float InHeight, float InRadius);
	bool TestCheckSphere(idcoli::Result& InResult, const idcoli::Input& InInput) const;
	bool TestCheckCapsule(idcoli::Result& InResult, const idcoli::Input& InInput) const;
	bool TestCheckLine(idcoli::Result& InResult, const idcoli::Input& InInput) const;
	bool TestResultSphere(idcoli::Result& InResult, const idcoli::Input& InInput) const;
	bool TestResultCapsule(idcoli::Result& InResult, const idcoli::Input& InInput) const;
	bool TestResultLine(idcoli::Result& InResult, const idcoli::Input& InInput) const;
	bool IsTestValid(const idcoli::Result& InResult, const idcoli::Input& InInput) const;

private:
	MM_INTRUSIVE_LIST_OBJ_CHILD(idcoli::ObjPhantom);
};

MM_NAMESPACE_END()
