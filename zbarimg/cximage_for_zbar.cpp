
#include <Windows.h>
#include "ximage.h"
#include "cximage_for_zbar.h"

MagickWand *NewMagickWand()
{
	return new MagickWand();
}

bool MagickReadImage(MagickWand *wand, const char *filename)
{
	wand->filePath.assign(filename);
	return MagickSetImageIndex(wand, 0);
}

int MagickGetNumberImages(MagickWand *wand)
{
	int n = wand->image.GetNumFrames();
	if (n == 0)
	{
		n = 1;
	}
	return n;
}

bool MagickSetImageIndex(MagickWand *wand, int index)
{
	wand->image.SetFrame(index);
	if (wand->image.Load(wand->filePath.c_str()))
	{
		wand->image.AlphaDelete();
	}
	else
	{
		wand->exceptionType = CorruptImageError;
	}

	wand->exceptionMessage.assign(wand->image.GetLastError());
	return false;
}

unsigned long MagickGetImageWidth(MagickWand *wand)
{
	return wand->image.GetWidth();
}

unsigned long MagickGetImageHeight(MagickWand *wand)
{
	return wand->image.GetHeight();
}

unsigned int MagickGetImagePixels(MagickWand *wand, const long x_offset, const long y_offset,
	const unsigned long columns, const unsigned long rows,
	const char *map, const StorageType storage,
	unsigned char *pixels)
{
	if (!wand->image.GrayScale())
	{
		wand->exceptionType = FilterError;
		return 0;
	}

	unsigned long destOff = 0;
	for (unsigned long y = 0; y < rows; y++)
	{
		const uint8_t *source = wand->image.GetBits(y + y_offset) + x_offset;
		memcpy(&pixels[destOff], source, columns);
		destOff += columns;
	}
	return rows;
}

void DestroyMagickWand(MagickWand *wand)
{
	delete wand;
}

void InitializeMagick(const char *argv0)
{

}

void DestroyMagick()
{

}

char *MagickGetException(const MagickWand *wand, ExceptionType *severity)
{
	*severity = wand->exceptionType;
	return const_cast<char *>(wand->exceptionMessage.c_str());
}

void *MagickRelinquishMemory(void *resource)
{
	return nullptr;
}

ImageType MagickGetImageType(MagickWand *wand)
{
	switch (wand->image.GetBpp()) {
	case 1:
		return BilevelType;
	case 4:
	case 8:
		return PaletteType;
	}
	return TrueColorType;
}

KernelInfo *AcquireKernelBuiltIn(const KernelInfoType type, const GeometryInfo *args)
{
	return NULL;
}

MagickBooleanType MagickMorphologyImage(MagickWand *wand, const MorphologyMethod method, const ssize_t iterations, const KernelInfo *kernel)
{
	for (ssize_t x = 0; x < iterations; x++) {
		switch (method) {
		case ErodeMorphology:
			if (!wand->image.Erode()) {
				return false;
			}
		}
	}

	return true;
}

MagickBooleanType MagickGaussianBlurImage(MagickWand *wand, const double radius, const double sigma)
{
	return wand->image.GaussianBlur(radius);
}

MagickBooleanType MagickThresholdImage(MagickWand *wand, const double threshold)
{
	uint8_t value;

	if (threshold < 0) {
		value = 0;
	}
	else if (threshold >= 255) {
		value = 255;
	}
	else {
		value = uint8_t(threshold);
	}

	return wand->image.Threshold(value);
}
