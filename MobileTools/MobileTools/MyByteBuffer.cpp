#include "StdAfx.h"
#include "MyByteBuffer.h"

CMyByteBuffer::CMyByteBuffer(size_t size, Endian endian)
	: ByteBuffer(size,endian)
{
	_rpos = 0;
	_wpos = 0;
}

CMyByteBuffer::CMyByteBuffer(const ByteBuffer &byteBuffer)
	: ByteBuffer(byteBuffer)
{
	_rpos = 0;
	_wpos = _position;
}

CMyByteBuffer& CMyByteBuffer::operator=(const CMyByteBuffer &byteBuffer)
{
	// ByteBuffer's implementation
	if (this != &byteBuffer) {
		_size = byteBuffer._size;
		_position = byteBuffer._position;
		_endian = byteBuffer._endian;
		if (_data)
			free(_data);
		if (_size > 0) {
			_data = malloc(_size);
			memcpy(_data, byteBuffer._data, _size);
		} else {
			_data = 0;
		}
	}

	// CMyByteBuffer's code
	_rpos = 0;
	_wpos = _position;

	return *this;
}

CMyByteBuffer::~CMyByteBuffer()
{
	ByteBuffer::~ByteBuffer();
}

void CMyByteBuffer::resize(size_t size)
{
	ByteBuffer::resize(size);

	_rpos = min(_rpos, size-1);
	_wpos = min(_wpos, size-1);
}


bool CMyByteBuffer::putInt32(int32_t val, size_t position)
{
	bool bRet;

	if ( position == SIZE_MAX ) {
		bRet = ByteBuffer::putInt32(val, _wpos);
	} else {
		bRet = ByteBuffer::putInt32(val, position);
	}

	if ( bRet == true ) {
		if ( position != SIZE_MAX ) {
			_wpos = position;
		}
		_wpos += sizeof(int32_t);
	}

	return bRet;
}

int32_t CMyByteBuffer::getInt32(size_t position)
{
	return ByteBuffer::getInt32(position);
}

bool CMyByteBuffer::putInt16(int16_t val, size_t position)
{
	bool bRet;

	if ( position == SIZE_MAX ) {
		bRet = ByteBuffer::putInt16(val, _wpos);
	} else {
		bRet = ByteBuffer::putInt16(val, position);
	}

	if ( bRet == true ) {
		if ( position != SIZE_MAX ) {
			_wpos = position;
		}
		_wpos += sizeof(int16_t);
	}

	return bRet;
}

int16_t CMyByteBuffer::getInt16(size_t position)
{
	return ByteBuffer::getInt16(position);
}

bool CMyByteBuffer::putInt64(int64_t val, size_t position)
{
	bool bRet;

	if ( position == SIZE_MAX ) {
		bRet = ByteBuffer::putInt64(val, _wpos);
	} else {
		bRet = ByteBuffer::putInt64(val, position);
	}

	if ( bRet == true ) {
		if ( position != SIZE_MAX ) {
			_wpos = position;
		}
		_wpos += sizeof(int64_t);
	}

	return bRet;
}

int64_t CMyByteBuffer::getInt64(size_t position)
{
	return ByteBuffer::getInt64(position);
}

bool CMyByteBuffer::putUInt32(uint32_t val, size_t position)
{
	bool bRet;

	if ( position == SIZE_MAX ) {
		bRet = ByteBuffer::putUInt32(val, _wpos);
	} else {
		bRet = ByteBuffer::putUInt32(val, position);
	}

	if ( bRet == true ) {
		if ( position != SIZE_MAX ) {
			_wpos = position;
		}
		_wpos += sizeof(uint32_t);
	}

	return bRet;
}

uint32_t CMyByteBuffer::getUInt32(size_t position)
{
	return ByteBuffer::getUInt32(position);
}

bool CMyByteBuffer::putUInt16(uint16_t val, size_t position)
{
	bool bRet;

	if ( position == SIZE_MAX ) {
		bRet = ByteBuffer::putUInt16(val, _wpos);
	} else {
		bRet = ByteBuffer::putUInt16(val, position);
	}

	if ( bRet == true ) {
		if ( position != SIZE_MAX ) {
			_wpos = position;
		}
		_wpos += sizeof(uint16_t);
	}

	return bRet;
}

uint16_t CMyByteBuffer::getUInt16(size_t position)
{
	return ByteBuffer::getUInt16(position);
}

bool CMyByteBuffer::putUInt64(uint64_t val, size_t position)
{
	bool bRet;

	if ( position == SIZE_MAX ) {
		bRet = ByteBuffer::putUInt64(val, _wpos);
	} else {
		bRet = ByteBuffer::putUInt64(val, position);
	}

	if ( bRet == true ) {
		if ( position != SIZE_MAX ) {
			_wpos = position;
		}
		_wpos += sizeof(uint64_t);
	}

	return bRet;
}

uint64_t CMyByteBuffer::getUInt64(size_t position)
{
	return ByteBuffer::getUInt64(position);
}

bool CMyByteBuffer::putFloat(float val, size_t position)
{
	bool bRet;

	if ( position == SIZE_MAX ) {
		bRet = ByteBuffer::putFloat(val, _wpos);
	} else {
		bRet = ByteBuffer::putFloat(val, position);
	}

	if ( bRet == true ) {
		if ( position != SIZE_MAX ) {
			_wpos = position;
		}
		_wpos += sizeof(float);
	}

	return bRet;
}

float CMyByteBuffer::getFloat(size_t position)
{
	return ByteBuffer::getFloat(position);
}

bool CMyByteBuffer::putDouble(double val, size_t position)
{
	bool bRet;

	if ( position == SIZE_MAX ) {
		bRet = ByteBuffer::putDouble(val, _wpos);
	} else {
		bRet = ByteBuffer::putDouble(val, position);
	}

	if ( bRet == true ) {
		if ( position != SIZE_MAX ) {
			_wpos = position;
		}
		_wpos += sizeof(double);
	}

	return bRet;
}

double CMyByteBuffer::getDouble(size_t position)
{
	return ByteBuffer::getDouble(position);
}

bool CMyByteBuffer::putChar(char val, size_t position)
{
	bool bRet;

	if ( position == SIZE_MAX ) {
		bRet = ByteBuffer::putChar(val, _wpos);
	} else {
		bRet = ByteBuffer::putChar(val, position);
	}

	if ( bRet == true ) {
		if ( position != SIZE_MAX ) {
			_wpos = position;
		}
		_wpos += sizeof(char);
	}

	return bRet;
}

char CMyByteBuffer::getChar(size_t position)
{
	return ByteBuffer::getChar(position);
}

bool CMyByteBuffer::putWChar(wchar_t val, size_t position)
{
	bool bRet;

	if ( position == SIZE_MAX ) {
		bRet = ByteBuffer::putWChar(val, _wpos);
	} else {
		bRet = ByteBuffer::putWChar(val, position);
	}

	if ( bRet == true ) {
		if ( position != SIZE_MAX ) {
			_wpos = position;
		}
		_wpos += sizeof(wchar_t);
	}

	return bRet;
}

wchar_t CMyByteBuffer::getWChar(size_t position)
{
	return ByteBuffer::getWChar(position);
}

bool CMyByteBuffer::putBytes(void *bytes, size_t size, size_t position)
{
	bool bRet;

	if ( position == SIZE_MAX ) {
		bRet = ByteBuffer::putBytes(bytes, size, _wpos);
	} else {
		bRet = ByteBuffer::putBytes(bytes, size, position);
	}

	if ( bRet == true ) {
		if ( position != SIZE_MAX ) {
			_wpos = position;
		}
		_wpos += size;
	}

	return bRet;
}

void CMyByteBuffer::readBytes(void *dest, size_t size, size_t position)
{
	if ( position == SIZE_MAX ) {
		ByteBuffer::readBytes(dest, size, _rpos);
	} else {
		ByteBuffer::readBytes(dest, size, position);
	}

	if ( position != SIZE_MAX ) {
		_rpos = position;
	}
	_rpos += size;
}


void CMyByteBuffer::rewind()
{
	if ( _rpos!=0 || _rpos!=_wpos ) {
		memmove(_data, (char*)_data+_rpos, _wpos-_rpos);
	}

	_rpos = 0;
	_wpos -= _rpos;

	// clear remained space after shrink
	memset((char*)_data+_wpos, 0, _size-_wpos);
}

size_t CMyByteBuffer::position(size_t newposition)
{
	return (size_t)0;
}

size_t CMyByteBuffer::currentPosition() const
{
	return (size_t)0;
}

void CMyByteBuffer::proceed(size_t steps)
{
	return;
}

void CMyByteBuffer::back(size_t steps)
{
	return;
}

size_t CMyByteBuffer::copyRaw(void *output, size_t start, size_t maxbytes) const
{
	return ByteBuffer::copyRaw(output, start, maxbytes);
}

size_t CMyByteBuffer::remaining() const
{
	return (_size-_wpos);
}

size_t CMyByteBuffer::capacity() const
{
	return ByteBuffer::capacity();
}




size_t CMyByteBuffer::getReadPosition() const
{
	return _rpos;
}

size_t CMyByteBuffer::setReadPosition(size_t newposition)
{
	_rpos = min(newposition, _size-1);

	return _rpos;
}

size_t CMyByteBuffer::getWritePosition() const
{
	return _wpos;
}

size_t CMyByteBuffer::setWritePosition(size_t newposition)
{
	_wpos = min(newposition, _size-1);

	return _wpos;
}

void* CMyByteBuffer::getInternalBuffer(size_t &availableSize) const
{
	availableSize = _wpos - _rpos;
	return (void*)((char*)_data+_rpos);
}
