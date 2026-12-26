#include "NoiseUtil.h"

static int32 Table[] =
{
	151, 160, 137, 91, 90, 15, 131, 13, 201, 95, 96, 53, 194, 233, 7, 225,
	140, 36, 103, 30, 69, 142, 8, 99, 37, 240, 21, 10, 23, 190, 6, 148,
	247, 120, 234, 75, 0, 26, 197, 62, 94, 252, 219, 203, 117, 35, 11, 32,
	57, 177, 33, 88, 237, 149, 56, 87, 174, 20, 125, 136, 171, 168, 68, 175,
	74, 165, 71, 134, 139, 48, 27, 166, 77, 146, 158, 231, 83, 111, 229, 122,
	60, 211, 133, 230, 220, 105, 92, 41, 55, 46, 245, 40, 244, 102, 143, 54,
	65, 25, 63, 161, 1, 216, 80, 73, 209, 76, 132, 187, 208, 89, 18, 169,
	200, 196, 135, 130, 116, 188, 159, 86, 164, 100, 109, 198, 173, 186, 3, 64,
	52, 217, 226, 250, 124, 123, 5, 202, 38, 147, 118, 126, 255, 82, 85, 212,
	207, 206, 59, 227, 47, 16, 58, 17, 182, 189, 28, 42, 223, 183, 170, 213,
	119, 248, 152, 2, 44, 154, 163, 70, 221, 153, 101, 155, 167, 43, 172, 9,
	129, 22, 39, 253, 19, 98, 108, 110, 79, 113, 224, 232, 178, 185, 112, 104,
	218, 246, 97, 228, 251, 34, 242, 193, 238, 210, 144, 12, 191, 179, 162, 241,
	81, 51, 145, 235, 249, 14, 239, 107, 49, 192, 214, 31, 181, 199, 106, 157,
	184, 84, 204, 176, 115, 121, 50, 45, 127, 4, 150, 254, 138, 236, 205, 93,
	222, 114, 67, 29, 24, 72, 243, 141, 128, 195, 78, 66, 215, 61, 156, 180,
	151, 160, 137, 91, 90, 15, 131, 13, 201, 95, 96, 53, 194, 233, 7, 225,
	140, 36, 103, 30, 69, 142, 8, 99, 37, 240, 21, 10, 23, 190, 6, 148,
	247, 120, 234, 75, 0, 26, 197, 62, 94, 252, 219, 203, 117, 35, 11, 32,
	57, 177, 33, 88, 237, 149, 56, 87, 174, 20, 125, 136, 171, 168, 68, 175,
	74, 165, 71, 134, 139, 48, 27, 166, 77, 146, 158, 231, 83, 111, 229, 122,
	60, 211, 133, 230, 220, 105, 92, 41, 55, 46, 245, 40, 244, 102, 143, 54,
	65, 25, 63, 161, 1, 216, 80, 73, 209, 76, 132, 187, 208, 89, 18, 169,
	200, 196, 135, 130, 116, 188, 159, 86, 164, 100, 109, 198, 173, 186, 3, 64,
	52, 217, 226, 250, 124, 123, 5, 202, 38, 147, 118, 126, 255, 82, 85, 212,
	207, 206, 59, 227, 47, 16, 58, 17, 182, 189, 28, 42, 223, 183, 170, 213,
	119, 248, 152, 2, 44, 154, 163, 70, 221, 153, 101, 155, 167, 43, 172, 9,
	129, 22, 39, 253, 19, 98, 108, 110, 79, 113, 224, 232, 178, 185, 112, 104,
	218, 246, 97, 228, 251, 34, 242, 193, 238, 210, 144, 12, 191, 179, 162, 241,
	81, 51, 145, 235, 249, 14, 239, 107, 49, 192, 214, 31, 181, 199, 106, 157,
	184, 84, 204, 176, 115, 121, 50, 45, 127, 4, 150, 254, 138, 236, 205, 93,
	222, 114, 67, 29, 24, 72, 243, 141, 128, 195, 78, 66, 215, 61, 156, 180,
};

static mm::Vec3 Directions[] =
{
	mm::Vec3(1.0f, 1.0f, 0.0f),
	mm::Vec3(-1.0f, 1.0f, 0.0f),
	mm::Vec3(1.0f, -1.0f, 0.0f),
	mm::Vec3(-1.0f, -1.0f, 0.0f),
	mm::Vec3(1.0f, 0.0f, 1.0f),
	mm::Vec3(-1.0f, 0.0f, 1.0f),
	mm::Vec3(1.0f, 0.0f, -1.0f),
	mm::Vec3(-1.0f, 0.0f, -1.0f),
	mm::Vec3(0.0f, 1.0f, 1.0f),
	mm::Vec3(0.0f, -1.0f, 1.0f),
	mm::Vec3(0.0f, 1.0f, -1.0f),
	mm::Vec3(0.0f, -1.0f, -1.0f),
	mm::Vec3(1.0f, 1.0f, 0.0f),
	mm::Vec3(0.0f, -1.0f, 1.0f),
	mm::Vec3(-1.0f, 1.0f, 0.0f),
	mm::Vec3(0.0f, -1.0f, -1.0f),
};

mm::Vec3 ptlib::NoiseUtil::Noise3D(const mm::Vec3& InPosition, float InInputFrequency, float InOutputAmplitude, uint32 InOctaveCount)
{
	mm::Vec3 Input = InPosition * InInputFrequency;
	float Frequency = 1.0f;
	float Amplitude = 0.5f;
	mm::Vec3 Output = mm::Vec3::Zero;

	for (uint32 i = 0; i < InOctaveCount; ++i)
	{
		mm::Vec3 Octave;

		Octave.X = Noise(Input.X * Frequency, Input.Y * Frequency, Input.Z * Frequency);
		Octave.Y = Noise((Input.X * Frequency) + 32.0f, (Input.Y * Frequency) + 78.0f, (Input.Z * Frequency) + 7.0f);
		Octave.Z = Noise((Input.X * Frequency) + 123.0f, (Input.Y * Frequency) + 11.0f, (Input.Z * Frequency) + 96.0f);

		Output += Octave * Amplitude;

		Amplitude = Amplitude * 0.5f;
		Frequency = Frequency * 2.0f;
	}

	return Output * InOutputAmplitude;
}

float ptlib::NoiseUtil::Noise(float InX, float InY, float InZ)
{
	float FracX = InX - mm::Math::Floor(InX);
	float FracY = InY - mm::Math::Floor(InY);
	float FracZ = InZ - mm::Math::Floor(InZ);
	uint8 IntX = mm::Math::Floor(InX);
	uint8 IntY = mm::Math::Floor(InY);
	uint8 IntZ = mm::Math::Floor(InZ);
	float AlphaX = (FracX * FracX * FracX) * ((FracX * ((FracX * 6.0f) - 15.0f)) + 10.0f);
	float AlphaY = (FracY * FracY * FracY) * ((FracY * ((FracY * 6.0f) - 15.0f)) + 10.0f);
	float AlphaZ = (FracZ * FracZ * FracZ) * ((FracZ * ((FracZ * 6.0f) - 15.0f)) + 10.0f);
	const int32* Left = &Table[Table[IntX] + IntY];
	const int32* Right = &Table[Table[IntX + 1] + IntY];
	const int32* BottomLeft = &Table[Left[0] + IntZ];
	const int32* BottomRight = &Table[Right[0] + IntZ];
	const int32* TopLeft = &Table[Left[1] + IntZ];
	const int32* TopRight = &Table[Right[1] + IntZ];

	float ValBottomLeftNear = mm::Vec3::Dot(mm::Vec3(FracX, FracY, FracZ), Directions[BottomLeft[0] & 0xF]);
	float ValBottomRightNear = mm::Vec3::Dot(mm::Vec3(FracX - 1.0f, FracY, FracZ), Directions[BottomRight[0] & 0xF]);
	float ValBottomNear = mm::Math::Lerp(ValBottomLeftNear, ValBottomRightNear, AlphaX);
	float ValTopLeftNear = mm::Vec3::Dot(mm::Vec3(FracX, FracY - 1.0f, FracZ), Directions[TopLeft[0] & 0xF]);
	float ValTopRightNear = mm::Vec3::Dot(mm::Vec3(FracX - 1.0f, FracY - 1.0f, FracZ), Directions[TopRight[0] & 0xF]);
	float ValTopNear = mm::Math::Lerp(ValTopLeftNear, ValTopRightNear, AlphaX);

	float ValBottomLeftFar = mm::Vec3::Dot(mm::Vec3(FracX, FracY, FracZ - 1.0f), Directions[BottomLeft[1] & 0xF]);
	float ValBottomRightFar = mm::Vec3::Dot(mm::Vec3(FracX - 1.0f, FracY, FracZ - 1.0f), Directions[BottomRight[1] & 0xF]);
	float ValBottomFar = mm::Math::Lerp(ValBottomLeftFar, ValBottomRightFar, AlphaX);
	float ValTopLeftFar = mm::Vec3::Dot(mm::Vec3(FracX, FracY - 1.0f, FracZ - 1.0f), Directions[TopLeft[1] & 0xF]);
	float ValTopRightFar = mm::Vec3::Dot(mm::Vec3(FracX - 1.0f, FracY - 1.0f, FracZ - 1.0f), Directions[TopRight[1] & 0xF]);
	float ValTopFar = mm::Math::Lerp(ValTopLeftFar, ValTopRightFar, AlphaX);

	float ValNear = mm::Math::Lerp(ValBottomNear, ValTopNear, AlphaY);
	float ValFar = mm::Math::Lerp(ValBottomFar, ValTopFar, AlphaY);

	return mm::Math::Lerp(ValNear, ValFar, AlphaZ);
}
