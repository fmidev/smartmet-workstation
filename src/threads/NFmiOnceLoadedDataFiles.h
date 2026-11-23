#pragma once

#include "NFmiMilliSecondTimer.h"
#include <mutex> 
#include <set> 
#include <string> 

struct NFmiCachedDataFileInfo;

class NFmiOnceLoadedDataFiles
{
    // Used also in local data loading (CFmiDataLoadingThread2) to prevent reading same corrupted local files over and over again.
    // Aletaan pit‰m‰‰n kirjaa mitk‰ tiedostot on jo kerran kopioitu (tai yritetty kopioida) serverilt‰ lokaali cacheen.
    // On tilanteita, miss‰ samaa tiedostoa yritet‰‰n ladata uudestaan ja uudestaan cacheen ja n‰in kulutetaan turhaan
    // verkkoa ja mahdollisesti puretaan zipattua tiedostoa jolloin kulutetaan turhaan CPU:ta.
    std::set<std::string> onceLoadedFilePathsOnServer_;
    // T‰m‰n avulla k‰ytet‰‰n ja t‰ytet‰‰n onceLoadedFilePathsOnServer_ containeria thread turvallisesti
    std::mutex onceLoadedFilePathsOnServerMutex_;
    NFmiNanoSecondTimer onceLoadedFilePathsOnServerTimer_;
public:
    NFmiOnceLoadedDataFiles();

    bool checkIfFileHasBeenLoadedEarlier(NFmiCachedDataFileInfo& cachedDataFileInfo);
    // These are used when the same kind of file bookkeeping is needed with some other file key (e.g. problematic local data files).
    // The key can be any string that identifies the file (e.g. file path combined with the file's time stamp).
    bool hasFileBeenMarked(const std::string& fileKey);
    void markFile(const std::string& fileKey);
private:
    void doClearanceChecks();
};
