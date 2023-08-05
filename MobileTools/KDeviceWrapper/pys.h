#define FIELDNAMECOUNT 12

const char fieldName[12][10] = {"Name", "Title", "Org", "NickName", "BDay", "Adr", "TEL", "EMAIL", "Note", "Photo", "URL", "X"};

const char addrKey[7][15] = {"", "", "street", "city", "state", "postal code", "country" };

enum NameTypes{ LAST, FIRST, MIDDLE, SPEECH, LIKE };
enum OrgTypes{ COMPANY, DEPARTMENT };
enum AdrTypes{ ADRWORK, ADRHOME };
enum TelTypes{ TELHOME, TELWORK, PAGER, MOBILE, IPHONE, DELEGATE, BBIBBI };
enum EmailTypes{ INTERNET };
enum ExtendedTypes{ AIM, YAHOO, JABBER, MSN, ICQ, OTHER };

int xmlTagCount[12] = { 5, 1, 2, 1, 1, 7, 3, 1, 1, 1, 1, 6 };
const char xmlTagName[12][7][20] = {
	{"last name", "first name", "middle name", "first name yomi", "suffix"}, 
	{"job title"}, 
	{"company name", "department"}, 
	{"nickname"}, 
	{"birthday"}, 
	{"work", "home" }, 
	{"home", "work", "pager"}, 
	{"other"}, {"notes"}, {"image"}, 
	{"other"}, 
	{"aim", "yahoo", "jabber", "msn", "icq", "other"}
};

