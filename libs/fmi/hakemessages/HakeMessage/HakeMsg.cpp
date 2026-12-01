#include "HakeMsg.h"
#include "NFmiMetTime.h"
#include "NFmiPoint.h"

#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>

using namespace std;

namespace
{
    // Tooltip texts are in local 8-bit code page, but the text fields in the Hake messages can be in UTF-8.
    // If given string is valid UTF-8 and has non-ascii characters, it is converted to local code page, otherwise it's returned as is.
    std::string ConvertPossibleUtf8ToLocalCodePage(const std::string& str)
    {
        if(str.empty())
            return str;
        bool hasNonAscii = false;
        for(unsigned char ch : str)
        {
            if(ch >= 0x80)
            {
                hasNonAscii = true;
                break;
            }
        }
        if(!hasNonAscii)
            return str;

        int wideSize = ::MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, str.c_str(), static_cast<int>(str.size()), nullptr, 0);
        if(wideSize <= 0)
            return str; // Not valid UTF-8, so it is already in local code page
        std::wstring wideStr(wideSize, L'\0');
        ::MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, str.c_str(), static_cast<int>(str.size()), &wideStr[0], wideSize);
        int localSize = ::WideCharToMultiByte(CP_ACP, 0, wideStr.c_str(), wideSize, nullptr, 0, nullptr, nullptr);
        if(localSize <= 0)
            return str;
        std::string localStr(localSize, '\0');
        ::WideCharToMultiByte(CP_ACP, 0, wideStr.c_str(), wideSize, &localStr[0], localSize, nullptr, nullptr);
        return localStr;
    }

    std::string MakeLatlonString(const NFmiPoint& latlon)
    {
        std::stringstream out;
        out.setf(std::ios::fixed);
        out << std::setprecision(4) << latlon.X() << ", " << latlon.Y();
        return out.str();
    }
}

namespace HakeMessage
{
    const HakeMsg HakeMsg::unInitialized = HakeMsg{};

    const NFmiMetTime& HakeMsg::StartTime(void) const
    { 
        return itsStartTime;
    }

    void HakeMsg::StartTime(const NFmiMetTime &newValue) 
    { 
        itsStartTime = newValue;
    }

    const NFmiMetTime& HakeMsg::SendingTime(void) const 
    { 
        return itsSendingTime;
    }

    void HakeMsg::SendingTime(const NFmiMetTime &newValue) 
    { 
        itsSendingTime = newValue;
    }

    const string& HakeMsg::Number(void) const
    { 
        return itsNumber;
    }

    void HakeMsg::Number(const string &newValue) 
    { 
        itsNumber = newValue;
    }

    const string& HakeMsg::TypeStr(void) const 
    { 
        return itsTypeStr;
    }

    void HakeMsg::TypeStr(const string &newValue) 
    { 
        itsTypeStr = newValue;
    }

    int HakeMsg::Category(void) const 
    { 
        return itsCategory;
    }

    void HakeMsg::Category(int newValue) 
    {
        itsCategory = newValue;
    }

    int HakeMsg::MessageLevel(void) const 
    {
        return itsMessageLevel;
    }

    void HakeMsg::MessageLevel(int newValue) 
    {
        itsMessageLevel = newValue;
    }

    const string& HakeMsg::MessageStr(void) const  
    {
        return itsMessageStr;
    }

    void HakeMsg::MessageStr(const string &newValue) 
    {
        itsMessageStr = newValue;
    }

    const string& HakeMsg::ReasonStr(void) const 
    {
        return itsReasonStr;
    }

    void HakeMsg::ReasonStr(const string &newValue) 
    {
        itsReasonStr = newValue;
    }

    const string& HakeMsg::MessageCenterId(void) const
    {
        return itsMessageCenterId;
    }

    void HakeMsg::MessageCenterId(const string& newValue)
    {
        itsMessageCenterId = newValue;
    }

    const string& HakeMsg::CountyStr(void) const 
    {
        return itsCountyStr;
    }

    void HakeMsg::CountyStr(const string &newValue) 
    {
        itsCountyStr = newValue;
    }

    const string& HakeMsg::CityDistrictStr(void) const 
    {
        return itsCityDistrictStr;
    }

    void HakeMsg::CityDistrictStr(const string &newValue) 
    {
        itsCityDistrictStr = newValue;
    }

    const string& HakeMsg::Address(void) const 
    {
        return itsAddress;
    }

    void HakeMsg::Address(const string &newValue) 
    {
        itsAddress = newValue;
    }

    const string& HakeMsg::Address2(void) const 
    {
        return itsAddress2;
    }

    void HakeMsg::Address2(const string &newValue) 
    {
        itsAddress2 = newValue;
    }

    const NFmiPoint& HakeMsg::LatlonPoint(void) const 
    { 
        return itsLatlonPoint;
    }

    void HakeMsg::LatlonPoint(const NFmiPoint &newValue) 
    {
        itsLatlonPoint = newValue;
    }

    const string& HakeMsg::TotalMessageStr(void) const 
    {
        return itsTotalMessageStr;
    }

    void HakeMsg::TotalMessageStr(const string &newValue) 
    {
        itsTotalMessageStr = newValue;
    }

    bool HakeMsg::IsFromXmlFormat() const
    {
        return fIsFromXmlFormat;
    }

    void HakeMsg::IsFromXmlFormat(bool newValue)
    {
        fIsFromXmlFormat = newValue;
    }

    // Json pohjaisesta viestistä otetaan vain seuraavat halutut kohdat: 
    // creation time, coordinates, municipality, street address, code, description
    std::string HakeMsg::MakeTooltipMessageStr() const
    {
        std::string messageString = "Alkuaika: " + itsStartTime.ToStr("YYYY-MM-DD HH:mm", kEnglish);
        messageString += "\n";
        messageString += "Koordinaatit: " + ::MakeLatlonString(itsLatlonPoint);
        messageString += "\n";
        messageString += "(" + ::ConvertPossibleUtf8ToLocalCodePage(itsCountyStr) + ", " + ::ConvertPossibleUtf8ToLocalCodePage(itsAddress) + ")";
        messageString += "\n";
        messageString += "Kategoria id: " + std::to_string(itsCategory);
        messageString += "\n";
        messageString += "Tyyppi: " + ::ConvertPossibleUtf8ToLocalCodePage(itsTypeStr);

        return messageString;
    }

}
