#include "LevelSolution.h"

#include <iostream>

#include "GameTypes.h"
#include "nlohmann/json.hpp"


namespace tri {
using namespace std;

LevelSolution::LevelSolution()
{
    LevelID = 0;
    SolutionID = 0;
}

void LevelSolution::SetBeacons(const std::vector<Beacon>& beacons)
{
    for (const Beacon& beacon : beacons) {
        sBeacon nbeacon;
        nbeacon.type = beacon.type;
        nbeacon.cell = beacon.cell;
        Beacons.push_back(nbeacon);
    }
}

bool LevelSolution::ValidateSolution(Level* level_)
{
    for (int i = 0; i < Beacons.size(); ++i)
    {
        sBeacon iBeacon = Beacons[i];
        CellPos cell = iBeacon.cell;
        if (!level_ || !level_->IsPathable(cell.x, cell.y)) {
            return false;
        }
        if (level_->At(cell.x, cell.y) == Tile::Hazard) {
            return false;
        }
        
        if (iBeacon.type < 0 || iBeacon.type > 2) {
            return false;
        }

        for (int j = i+1; j < Beacons.size(); ++j) {
            sBeacon jBeacon = Beacons[j];
            if (jBeacon.cell == iBeacon.cell && jBeacon.type == iBeacon.type) {
                return false;
            }

        }
    }
    return true;
}

// Save solution to JSON, dumps it into a file
bool LevelSolution::SaveSolution()
{
    try
    {
        nlohmann::json Solution;
        Solution["Level"] = LevelID;
        Solution["Solution"] = SolutionID;
        Solution["Beacons"] = {};
        for (const sBeacon& beacon : Beacons) 
        {
            nlohmann::json Beacon;
            Beacon["Type"] = beacon.type;
            Beacon["CellX"] = beacon.cell.x;
            Beacon["CellY"] = beacon.cell.y;
            Solution["Beacons"].push_back(Beacon);
            printf(Beacon.dump().c_str());
        }
        string j = Solution.dump() + '\0';
        printf(j.c_str());
        string fileTarget = "LevelSolution/LevelSolution_" + to_string(LevelID) + "_" + to_string(SolutionID) + ".json";
        bool success = SaveFileText(fileTarget.c_str(), j.data());
        if (!success)
        {
            std::filesystem::create_directory("LevelSolution");
            SaveFileText(fileTarget.c_str(), j.data());
        }
    }
    catch (const char* msg)
    {
        cout << msg << endl;
        return false;
    }
    return true;
}
// TODO: Add button to save and load solutions when youve entered a level
bool LevelSolution::LoadSolution(int iLevelID, int iSolutionID)
{
    try
    {
        string FileTarget = "LevelSolution/LevelSolution_" + to_string(iLevelID) + "_" + to_string(iSolutionID) + ".json";
        string SolutionPlainText = LoadFileText(FileTarget.c_str());
        //SolutionPlainText.erase(SolutionPlainText.size()-2);
        nlohmann::json Solution = nlohmann::json::parse(SolutionPlainText);
        SetLevelID(Solution["Level"]);
        SetSolutionID(Solution["Solution"]);
        vector<sBeacon> nBeacons;
        for (int i = 0; i < Solution["Beacons"].size(); ++i)
        {
            sBeacon beacon;
            beacon.type = Solution["Beacons"][i]["Type"];
            beacon.cell = {Solution["Beacons"][i]["CellX"], Solution["Beacons"][i]["CellY"]};
            nBeacons.push_back(beacon);
        }
        Beacons = nBeacons;
        //UnloadFileText(SolutionPlainText.data());
    }
    catch (const char* msg)
    {
        cout << msg << endl;
        return false;
    }
    return true;
}
}
