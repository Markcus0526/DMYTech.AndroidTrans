#pragma once
#include "bytebuffer.h"

using namespace GeetPutula;

class CMyByteBuffer :
	public GeetPutula::ByteBuffer
{
private:
	// new concepts
	size_t _rpos;
	size_t _wpos;

public:
	// ByteBuffer's redefinition
	CMyByteBuffer(size_t size = 256, Endian endian = BIG);
	CMyByteBuffer(const ByteBuffer&);
	CMyByteBuffer& operator=(const CMyByteBuffer&);
	~CMyByteBuffer();
	void resize(size_t size);

	bool putInt32(int32_t val, size_t position = SIZE_MAX);
	int32_t getInt32(size_t position = SIZE_MAX);
	bool putInt16(int16_t val, size_t position = SIZE_MAX);
	int16_t getInt16(size_t position = SIZE_MAX);
	bool putInt64(int64_t val, size_t position = SIZE_MAX);
	int64_t getInt64(size_t position = SIZE_MAX);
	bool putUInt32(uint32_t val, size_t position = SIZE_MAX);
	uint32_t getUInt32(size_t position = SIZE_MAX);
	bool putUInt16(uint16_t val, size_t position = SIZE_MAX);
	uint16_t getUInt16(size_t position = SIZE_MAX);
	bool putUInt64(uint64_t val, size_t position = SIZE_MAX);
	uint64_t getUInt64(size_t position = SIZE_MAX);
	bool putFloat(float val, size_t position = SIZE_MAX);
	float getFloat(size_t position = SIZE_MAX);
	bool putDouble(double val, size_t position = SIZE_MAX);
	double getDouble(size_t position = SIZE_MAX);
	bool putChar(char val, size_t position = SIZE_MAX);
	char getChar(size_t position = SIZE_MAX);
	bool putWChar(wchar_t val, size_t position = SIZE_MAX);
	wchar_t getWChar(size_t position = SIZE_MAX);
	bool putBytes(void *bytes, size_t size, size_t position = SIZE_MAX);
	void readBytes(void *dest, size_t size, size_t position = SIZE_MAX);

	size_t position(size_t newposition); // @deprecated@ returns zero, do nothing
	size_t currentPosition() const; // @deprecated@ returns zero, do nothing
	void proceed(size_t steps); // @deprecated@ returns zero, do nothing
	void back(size_t steps); // @deprecated@ returns zero, do nothing
	size_t copyRaw(void *output, size_t start, size_t maxbytes) const;
	size_t capacity() const;

	// New functions
	size_t getReadPosition() const;
	size_t setReadPosition(size_t newposition);
	size_t getWritePosition() const;
	size_t setWritePosition(size_t newposition);
	void rewind(); // this is not ByteBuffer's rewind()
	size_t remaining() const; // this is not ByteBuffer's remaining()
	void* getInternalBuffer(size_t &availableSize) const; // do not free returned buffer
};

