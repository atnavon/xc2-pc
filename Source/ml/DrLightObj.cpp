#include "DrLightObj.h"

ml::DrLightObj::DrLightObj(ml::DrPixelManager* InPixelManager)
{
	PixelManager = InPixelManager;
}

ml::DrLightObj::~DrLightObj()
{
}

void ml::DrLightObj::Update(ml::DrLightManager* InLightManager)
{
}

void ml::DrLightObj::Release()
{
	Flags.Set(ml::DrLightObjFlag_PendingReleaseEven + ml::DrDblNext);
}

void ml::DrLightObj::ReleaseInstant()
{
	Flags.Set(ml::DrLightObjFlag_PendingReleaseEven);
	Flags.Set(ml::DrLightObjFlag_PendingReleaseOdd);
}

void ml::DrLightObj::SetSoftShadow(bool bInEnable)
{
	if (bInEnable)
	{
		Flags.Set(ml::DrLightObjFlag_SoftShadow);
	}
	else
	{
		Flags.Clear(ml::DrLightObjFlag_SoftShadow);
	}
}

void ml::DrLightObj::SetCacheShadow(bool bInEnable)
{
	if (bInEnable)
	{
		Flags.Set(ml::DrLightObjFlag_CacheShadow);
	}
	else
	{
		Flags.Clear(ml::DrLightObjFlag_CacheShadow);
	}
}

void ml::DrLightObj::SetCharShadow(bool bInEnable)
{
	if (bInEnable)
	{
		Flags.Set(ml::DrLightObjFlag_CharShadow);
	}
	else
	{
		Flags.Clear(ml::DrLightObjFlag_CharShadow);
	}
}

void ml::DrLightObj::SetBaseMapShadow(bool bInEnable)
{
	if (bInEnable)
	{
		Flags.Set(ml::DrLightObjFlag_BaseMapShadow);
	}
	else
	{
		Flags.Clear(ml::DrLightObjFlag_BaseMapShadow);
	}
}

void ml::DrLightObj::SetInstMapShadow(bool bInEnable)
{
	if (bInEnable)
	{
		Flags.Set(ml::DrLightObjFlag_InstMapShadow);
	}
	else
	{
		Flags.Clear(ml::DrLightObjFlag_InstMapShadow);
	}
}

void ml::DrLightObj::SetSubtract(bool bInEnable)
{
	if (bInEnable)
	{
		Flags.Set(ml::DrLightObjFlag_Subtract);
	}
	else
	{
		Flags.Clear(ml::DrLightObjFlag_Subtract);
	}
}

void ml::DrLightObj::SetCulled(bool bInCulled)
{
	if (bInCulled)
	{
		Flags.Set(ml::DrLightObjFlag_Culled);
	}
	else
	{
		Flags.Clear(ml::DrLightObjFlag_Culled);
	}
}

ml::DrLightObjType ml::DrLightObj::GetType() const
{
	return Type;
}

bool ml::DrLightObj::IsShadow() const
{
	return Flags.Test(ml::DrLightObjFlag_Shadow);
}

bool ml::DrLightObj::IsCacheShadow() const
{
	return Flags.Test(ml::DrLightObjFlag_CacheShadow);
}

bool ml::DrLightObj::IsCharShadow() const
{
	return Flags.Test(ml::DrLightObjFlag_CharShadow);
}

bool ml::DrLightObj::IsBaseMapShadow() const
{
	return Flags.Test(ml::DrLightObjFlag_BaseMapShadow);
}

bool ml::DrLightObj::IsInstMapShadow() const
{
	return Flags.Test(ml::DrLightObjFlag_InstMapShadow);
}

bool ml::DrLightObj::IsPendingRelease() const
{
	return Flags.Test(ml::DrLightObjFlag_PendingReleaseEven + ml::DrDblNow);
}

bool ml::DrLightObj::IsSubtract() const
{
	return Flags.Test(ml::DrLightObjFlag_Subtract);
}

bool ml::DrLightObj::IsCulled() const
{
	return Flags.Test(ml::DrLightObjFlag_Culled);
}
