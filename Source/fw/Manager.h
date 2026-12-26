#pragma once

#include "fw.h"

MM_NAMESPACE(fw)

enum ManagerFlag : uint8
{
	ManagerFlag_Initialized,
	ManagerFlag_Finalized,
	ManagerFlag_COUNT,
};

MM_ENUM_BITMAP(ManagerFlag, ManagerFlags);

class Manager
{
public:
	Manager();
	virtual ~Manager();
	virtual bool Initialize();
	virtual bool Finalize();
	virtual bool IsInitialized() const;
	virtual bool IsFinalized() const;
	void SetInitialized();
	void SetFinalized();

private:
	fw::ManagerFlags ManagerFlags;
};

MM_NAMESPACE_END()
