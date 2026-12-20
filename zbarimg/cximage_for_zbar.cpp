
#include <Windows.h>
#include "ximage.h"
#include "cximage_for_zbar.h"

MagickWand *ImageUtilNew()
{
	return new MagickWand();
}

bool ImageUtilReadImageFile(MagickWand *wand, const char *filename)
{
	wand->filePath.assign(filename);
	return ImageUtilSetImageIndex(wand, 0);
}

int ImageUtilGetNumberImages(MagickWand *wand)
{
	int n = wand->image.GetNumFrames();
	if (n == 0)
	{
		n = 1;
	}
	return n;
}

bool ImageUtilSetImageIndex(MagickWand *wand, int index)
{
	wand->image.SetFrame(index);
	if (wand->image.Load(wand->filePath.c_str()))
	{
		wand->image.AlphaDelete();
		wand->exceptionType = UndefinedException;
		wand->exceptionMessage.clear();
		return true;
	}
	else
	{
		wand->exceptionType = CorruptImageError;
		wand->exceptionMessage.assign(wand->image.GetLastError());
		return false;
	}
}

unsigned long ImageUtilGetImageWidth(MagickWand *wand)
{
	return wand->image.GetWidth();
}

unsigned long ImageUtilGetImageHeight(MagickWand *wand)
{
	return wand->image.GetHeight();
}

unsigned int ImageUtilGetIntensityImagePixels(MagickWand *wand, unsigned char *pixels)
{
	if (!wand->image.GrayScale())
	{
		wand->exceptionType = FilterError;
		return 0;
	}

	const unsigned long x_offset = 0;
	const unsigned long y_offset = 0;
	const unsigned long columns = wand->image.GetWidth();
	const unsigned long rows = wand->image.GetHeight();

	unsigned long destOff = 0;
	for (unsigned long y = 0; y < rows; y++)
	{
		const uint8_t *source = wand->image.GetBits(y + y_offset) + x_offset;
		memcpy(&pixels[destOff], source, columns);
		destOff += columns;
	}
	return rows;
}

void ImageUtilDestroy(MagickWand *wand)
{
	delete wand;
}

void ImageUtilInitialize(const char *argv0)
{

}

void ImageUtilUninit()
{

}

char *ImageUtilGetException(const MagickWand *wand, ExceptionType *severity)
{
	*severity = wand->exceptionType;
	return const_cast<char *>(wand->exceptionMessage.c_str());
}

void *ImageUtilRelinquishMemory(void *resource)
{
	return nullptr;
}

MagickBooleanType ImageUtilIsImageTypeBilevel(MagickWand *wand)
{
	switch (wand->image.GetBpp()) {
	case 1:
		return true;
	default:
		return false;
	}
}

MagickBooleanType ImageUtilErodeMorphology(MagickWand *wand, int ksize)
{
	return wand->image.Erode(ksize);
}

MagickBooleanType ImageUtilGaussianBlurImage(MagickWand *wand, double radius)
{
	return wand->image.GaussianBlur(radius);
}

MagickBooleanType ImageUtilThresholdImage(MagickWand *wand, double threshold)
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

bool ImageUtilSavePngTo(MagickWand* wand, const char* filename)
{
	return wand->image.Save(filename, CXIMAGE_FORMAT_PNG);
}
