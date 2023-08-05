#pragma once


// Packet Design

typedef enum {
	PACKET_TYPE_NONE = 0,

	PACKET_TYPE_REQ = 1,
	PACKET_TYPE_RSP,
	PACKET_TYPE_NTF
} ENPacketType;

typedef enum {
	CMD_NONE = 0,
	CMD_INIT = 1,
	CMD_WDOG = 2,
	CMD_CCNT = 3,
	CMD_CGDT = 4,
	CMD_CPDT = 5,
	CMD_LCNT = 6,
	CMD_LGDT = 7,
	CMD_LPDT = 8,
	CMD_SCNT = 9,
	CMD_SGDT = 10,
	CMD_SPDT = 11,
	CMD_PCNT = 12,
	CMD_PGDT = 13,
	CMD_PPDT = 14,
	CMD_MCNT = 15,
	CMD_MGDT = 16,
	CMD_MPDT = 17,
	CMD_VCNT = 18,
	CMD_VGDT = 19,
	CMD_VPDT = 20,
	CMD_ACNT = 21,
	CMD_AGDT = 22,
	CMD_APDT = 23,
	CMD_CLRD = 24
} ENCommand;

#pragma pack (1)
typedef struct {
	USHORT n2SrcPort;
	USHORT n2DstPort;
	UCHAR n1PacketType;
	UCHAR n1Cmd;
	USHORT n2DataLen;
	ULONG n4SeqNum;
	ULONG n4Reserved1;
	USHORT n2Reserved2;
	USHORT n2Checksum;
} STPacketHeader;
#pragma pack ()

// CPacketBase declaration

class CPacketBase
{
protected:
	CPacketBase();

public:
	~CPacketBase(void);

	//virtual void serialize(void **o_ppBuf, int *o_nBufLen) = 0;
	//virtual void deserialize(const void *i_pBuf, int i_nBufLen) = 0;

public:
	// -------------- getter/setters for header -----------------

	ENPacketType getPacketType();
	//void setPacketType(ENPacketType i_enPktType);
	ENCommand getCommand();
	//void setCommand(ENCommand i_enCmd);
	int getDataLen();

	// -------------- buffer management ---------------
	void* getBuffer();
	int getBufferLen();

	// do not check the length of 'i_pBuf'.
	// void loadFromBuffer(void *i_pBuf);

	// return newly allocated packet
	static CPacketBase* parse(const void *i_pBuf, int i_nParseableLen);

protected:
	void *m_pBuf;
	int m_nBufLen; // m_pBuf의 길이를 나타냄. 자료를 전송할 때에는 STPacketHeader의 n2DataLen마당만큼의 자료만을 전송해야 함.
};

