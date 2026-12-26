#include "StreamManager.h"

#include "ObjAcc.h"
#include "ObjImage.h"
#include "ObjLayout.h"
#include "Util.h"

#include "bdat/Sheet.h"

#include "fw/LocalizeResource.h"
#include "fw/RenderResource.h"

ui::StreamManager::StreamManager()
{
	FallbackResource <<= fw::RenderResource::Request(ui::Mem_Resource, ui::Util::MakePathImage("cmn_stream_dummy"));
}

ui::StreamManager::~StreamManager()
{
	for (auto Iter = DynamicImages.Iter(); Iter; ++Iter)
	{
		ui::StreamDynamicImage* Image = *Iter;

		mm::Release(Image->StreamingResource);
		mm::Release(Image->Resource);

		Iter.DeleteCurrent(ui::Mem_Proc);
	}

	for (auto Iter = Images.Iter(); Iter; ++Iter)
	{
		ui::StreamImage* Image = *Iter;

		mm::Release(Image->Resource);

		Iter.DeleteCurrent(ui::Mem_Proc);
	}

	for (auto Iter = Lists.Iter(); Iter; ++Iter)
	{
		Iter.DeleteCurrent(ui::Mem_Proc);
	}
}

void ui::StreamManager::Update()
{
	for (auto Iter = Images.Iter(); Iter; ++Iter)
	{
		ui::StreamImage* Image = *Iter;
		ui::ObjImage* ImageObj = ui::Util::GetImageObj(Image->ObjHandle);

		if (not ImageObj or ImageObj->IsTerm())
		{
			mm::SafeRelease(Image->Resource);

			Iter.DeleteCurrent(ui::Mem_Proc);
		}
		else if (ImageObj->IsStreaming() and Image->Resource->IsLoaded())
		{
			ImageObj->SetImageData(Image->Resource->GetAssetData());
			ImageObj->SetStreaming(false);
		}
	}

	for (auto Iter = DynamicImages.Iter(); Iter; ++Iter)
	{
		ui::StreamDynamicImage* Image = *Iter;
		ui::ObjLayout* LayoutObj = ui::Util::GetLayoutObj(Image->LayoutObjHandle);

		if (LayoutObj->IsTerm())
		{
			mm::SafeRelease(Image->Resource);
			mm::SafeRelease(Image->StreamingResource);

			Iter.DeleteCurrent(ui::Mem_Proc);
		}
		else
		{
			if (Image->bStreaming and Image->StreamingResource->IsLoaded())
			{
				ui::ObjImage* ImageObj = mm::RTTI::Cast<ui::ObjImage>(LayoutObj->SearchChildObj(ui::Name(Image->ObjName, Image->ObjNameHash)));
				void* BinData = Image->StreamingResource->GetAssetData();

				if (ImageObj)
				{
					ImageObj->SetImageData(BinData);
					ImageObj->SetStreaming(false);
				}
				else
				{
					ImageObj = ui::ObjImage::Create(LayoutObj, BinData, 0, false, ui::Name(Image->ObjName, Image->ObjNameHash));

					ImageObj->ImportDisplayInfo();
					ImageObj->SetPriority(LayoutObj->GetPriority());

					LayoutObj->AddChild(ImageObj, Image->LayoutObjHandle);

					ImageObj->Release();
					ImageObj->SetCenter(true);
					ImageObj->SetDuplicate(true);

					if (Image->MaskObjHandle)
					{
						if (ui::ObjImage* MaskObj = ui::Util::GetImageObj(Image->MaskObjHandle))
						{
							if (MaskObj->IsMask())
							{
								ImageObj->SetMaskObj(MaskObj);
							}
						}
					}
				}

				LayoutObj->SetStreaming(false);

				mm::SafeRelease(Image->Resource);

				Image->Resource = Image->StreamingResource;
				Image->StreamingResource = nullptr;
				Image->bStreaming = false;
			}
		}
	}
}

void ui::StreamManager::CreateImage(ui::Name InName, ui::ObjHandle InLayoutObjHandle, const char* InFileName, ui::ObjHandle InMaskObjHandle)
{
	ui::StreamDynamicImage* Image = nullptr;

	for (ui::StreamDynamicImage* IterImage : DynamicImages)
	{
		if (IterImage->LayoutObjHandle == InLayoutObjHandle and IterImage->ObjNameHash == InName.NameHash)
		{
			Image = IterImage;

			break;
		}
	}

	if (not Image)
	{
		Image = mm::New<ui::StreamDynamicImage>(MM_TAG_ALLOC(ui::Mem_Proc));
		Image->ObjName = InName.Text;
		Image->ObjNameHash = InName.NameHash;
		Image->LayoutObjHandle = InLayoutObjHandle;
		Image->MaskObjHandle = InMaskObjHandle;

		DynamicImages.Add(Image);
	}

	mm::Str128 ImagePath = ui::Util::MakePathImage(InFileName);

	if (Image->Resource and Image->Resource->IsLoaded())
	{
		if (const char* CurrentPath = Image->Resource->GetAssetPath())
		{
			if (ImagePath.Equals(CurrentPath))
			{
				return;
			}
		}
	}

	mm::SafeRelease(Image->StreamingResource);

	ui::ObjLayout* LayoutObj = ui::Util::GetLayoutObj(Image->LayoutObjHandle);

	Image->StreamingResource = fw::RenderResource::Request(ui::Mem_Resource, ImagePath);
	Image->bStreaming = true;

	LayoutObj->SetStreaming(true);
}

void ui::StreamManager::CreateImage2(ui::Name InName, ui::ObjHandle InLayoutObjHandle, const char* InFileName, ui::ObjHandle InMaskObjHandle)
{
	ui::StreamDynamicImage* Image = nullptr;

	for (ui::StreamDynamicImage* IterImage : DynamicImages)
	{
		if (IterImage->LayoutObjHandle == InLayoutObjHandle and IterImage->ObjNameHash == InName.NameHash)
		{
			Image = IterImage;

			break;
		}
	}

	if (not Image)
	{
		Image = mm::New<ui::StreamDynamicImage>(MM_TAG_ALLOC(ui::Mem_Proc));
		Image->ObjName = InName.Text;
		Image->ObjNameHash = InName.NameHash;
		Image->LayoutObjHandle = InLayoutObjHandle;
		Image->MaskObjHandle = InMaskObjHandle;

		DynamicImages.Add(Image);
	}

	mm::Str128 ImagePath = ui::Util::MakePathImage(InFileName);

	if (not Image->bStreaming and not Image->StreamingResource)
	{
		if (Image->Resource and Image->Resource->IsLoaded())
		{
			if (const char* CurrentPath = Image->Resource->GetAssetPath())
			{
				if (ImagePath.Equals(CurrentPath))
				{
					return;
				}
			}
		}
	}

	mm::SafeRelease(Image->StreamingResource);

	Image->StreamingResource = fw::RenderResource::Request(ui::Mem_Resource, ImagePath);

	ui::ObjLayout* LayoutObj = ui::Util::GetLayoutObj(Image->LayoutObjHandle);
	ui::ObjImage* ImageObj = mm::RTTI::Cast<ui::ObjImage>(LayoutObj->SearchChildObj(ui::Name(Image->ObjName, Image->ObjNameHash)));

	if (ImageObj and Image->StreamingResource->IsLoaded())
	{
		ImageObj->SetImageData(Image->StreamingResource->GetAssetData());
		ImageObj->SetStreaming(false);

		mm::SafeRelease(Image->Resource);

		Image->Resource = Image->StreamingResource;
		Image->StreamingResource = nullptr;
		Image->bStreaming = false;

		LayoutObj->SetStreaming(false);
		ImageObj->SetStreaming(false);
	}
	else
	{
		Image->bStreaming = true;

		LayoutObj->SetStreaming(true);

		if (ImageObj)
		{
			ImageObj->SetStreaming(true);
			ImageObj->SetStreamingHide(true);
		}
	}
}

void ui::StreamManager::DeleteImage(ui::Name InName, ui::ObjHandle InLayoutObjHandle)
{
	ui::StreamDynamicImage* Image = nullptr;

	for (ui::StreamDynamicImage* IterImage : DynamicImages)
	{
		if (IterImage->LayoutObjHandle == InLayoutObjHandle and IterImage->ObjNameHash == InName.NameHash)
		{
			Image = IterImage;

			break;
		}
	}

	if (not Image)
	{
		return;
	}

	ui::ObjAcc LayoutObjAcc(InLayoutObjHandle);

	LayoutObjAcc[ui::Name(Image->ObjName, Image->ObjNameHash)].SetTerm();

	mm::SafeRelease(Image->Resource);
	mm::SafeRelease(Image->StreamingResource);

	DynamicImages.Delete(ui::Mem_Proc, Image);
}

void ui::StreamManager::Start(uint32 InListHandle, ui::ObjHandle InObjHandle, uint32 InImageIndex)
{
	ui::StreamImage* Image = nullptr;

	for (ui::StreamImage* IterImage : Images)
	{
		if (IterImage->ObjHandle == InObjHandle)
		{
			Image = IterImage;

			break;
		}
	}

	ui::StreamImageList* List = nullptr;

	for (ui::StreamImageList* IterList : Lists)
	{
		if (IterList->Handle == InListHandle)
		{
			List = IterList;

			break;
		}
	}

	if (not List)
	{
		return;
	}

	if (not List->Sheet)
	{
		return;
	}

	ui::ObjImage* ImageObj = ui::Util::GetImageObj(InObjHandle);

	if (not ImageObj)
	{
		return;
	}

	if (not Image)
	{
		Image = mm::New<ui::StreamImage>(MM_TAG_ALLOC(ui::Mem_Proc));
		Image->ObjHandle = InObjHandle;

		Images.Add(Image);
	}

	const char* ImageName;

	if (List->Sheet->IsValidRowId(InImageIndex))
	{
		ui::ObjAcc ObjAcc(InObjHandle);

		ImageName = List->Sheet->GetString("filename", InImageIndex);

		if (ObjAcc.IsStreamImage2())
		{
			if (List->Sheet->GetProperty("filename_2nd"))
			{
				if (const char* ImageName2 = mm::String::NullIfEmpty(List->Sheet->GetString("filename_2nd", InImageIndex)))
				{
					ImageName = ImageName2;
				}
			}
		}

		if (ObjAcc.IsStreamImage3())
		{
			if (List->Sheet->GetProperty("filename_3rd"))
			{
				if (const char* ImageName3 = mm::String::NullIfEmpty(List->Sheet->GetString("filename_3rd", InImageIndex)))
				{
					ImageName = ImageName3;
				}
			}
		}
	}
	else
	{
		ImageName = "cmn_stream_dummy";
	}

	mm::Str128 ImagePath = ui::Util::MakePathImage(ImageName);
	fw::CommonResource* PrevResource = Image->Resource;

	if (PrevResource and PrevResource->IsLoaded())
	{
		if (const char* AssetPath = PrevResource->GetAssetPath())
		{
			if (ImagePath.Equals(AssetPath))
			{
				return;
			}
		}
	}

	if (ImageObj->IsLocalize())
	{
		Image->Resource = fw::LocalizeResource::Request(ui::Mem_Resource, ImagePath);
	}
	else
	{
		Image->Resource = fw::RenderResource::Request(ui::Mem_Resource, ImagePath);
	}

	if (not Image->Resource)
	{
		Image->Resource = PrevResource;

		return;
	}

	if (Image->Resource->IsLoaded())
	{
		ImageObj->SetImageData(Image->Resource->GetAssetData());
	}
	else
	{
		ImageObj->SetStreaming(true);

		if (not PrevResource)
		{
			ImageObj->SetImageData(FallbackResource->GetAssetData());
		}
	}

	if (PrevResource)
	{
		PrevResource->Release();
	}
}

uint32 ui::StreamManager::RegisterList(const bdat::Sheet* InSheet)
{
	for (const ui::StreamImageList* List : Lists)
	{
		if (List->Sheet == InSheet)
		{
			return List->Handle;
		}
	}

	ui::StreamImageList* List = mm::New<ui::StreamImageList>(MM_TAG_ALLOC(ui::Mem_Proc));

	List->Handle = mm::String::Hash(InSheet->GetName());
	List->Sheet = InSheet;

	Lists.Add(List);

	return List->Handle;
}

uint32 ui::StreamManager::GetListImageCount(uint32 InListHandle) const
{
	for (const ui::StreamImageList* List : Lists)
	{
		if (List->Handle == InListHandle)
		{
			return List->Sheet->GetFirstRowId() + List->Sheet->GetRowCount();
		}
	}

	return 0;
}
