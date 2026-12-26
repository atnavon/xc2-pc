#pragma once

#include "ssd.h"

#include "Object.h"

MM_NAMESPACE(ssd)

class Group : public ssd::Object
{
public:
	Group();
	virtual ~Group() override;
	void Initialize(uint32 InId, uint32 InSoundMax);
	uint32 GetId() const;

private:
	uint32 Id = NO_INDEX;
	uint32 SoundMax = 256;
};

MM_NAMESPACE_END()
