#pragma once

#include "ml.h"

#include "DrLightObj.h"

#include "mm/IntrusiveList.h"

MM_NAMESPACE(ml)

class DrLightObjAmbient : public ml::DrLightObj
{
public:
	explicit DrLightObjAmbient(ml::DrPixelManager* InPixelManager);
	void SetColor(const mm::Col3& InValue);
	const mm::Col3& GetColor() const;

private:
	MM_INTRUSIVE_LIST_OBJ(ml::DrLightObjAmbient);
	mm::Col3 Color = mm::Col3::Black;
};

MM_NAMESPACE_END()
