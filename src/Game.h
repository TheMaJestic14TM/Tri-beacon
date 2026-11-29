#pragma once

#include "GameTypes.h"
#include "Level.h"
#include <memory>
#include "LevelSolution.h"

namespace tri {
/**
 * @brief Controls the menu, current level, minions, and run state
 * @details Minions follow unvisited green beacons and collect cargo stations
 * when they enter a station's 5 by 5 area. They return to the start after
 * visiting every station. Beacons affect the route cost used by A star.
 */
class Game {
public:
    /** @brief Load the level list and prepare the first level */
    Game();

    /** @brief Reset the current level and run data */
    void Reset();
    /**
     * @brief Update the level and active minions
     * @param deltaTime Time since the last update in seconds
     */
    void Update(float deltaTime);
    /** @brief Read keyboard and mouse input */
    void HandleInput();
    /** @brief Start the current level run */
    void StartRun();
    /** @brief End the current run without winning */
    void EndRun();
    void GiveUp();

    /** @brief Get the current level, or null when none is loaded */
    const Level* CurrentLevel() const { return level_.get(); }
    /** @brief Get all minions currently in the run */
    const std::vector<Minion>& Minions() const { return minions_; }
    /** @brief Get all beacons placed by the player */
    const std::vector<Beacon>& Beacons() const { return beacons_; }
    /** @brief Get the current run statistics */
    const GameStats& Stats() const { return stats_; }
    /** @brief Get the current short message */
    const Notice& CurrentNotice() const { return notice_; }
    /** @brief Get the type of beacon selected by the player */
    int SelectedBeaconType() const { return selectedBeaconType_; }
    /**
     * @brief Count placed beacons of one type
     * @param type Beacon type to count
     * @return Number of matching beacons
     */
    int BeaconCount(int type) const;
    /** @brief Get the beacon cost for this run */
    int RunBeaconCost() const { return runBeaconCost_; }
    /** @brief Get the number of cargo stations on the current level */
    int StationCount() const;
    /** @brief Check whether the player can start the run */
    bool CanStart() const;
    /** @brief Check whether the run is paused */
    bool IsPaused() const { return paused_; }
    /** @brief Check whether the run has started */
    bool HasStarted() const { return started_; }
    /** @brief Check whether the run is active */
    bool IsRunning() const { return running_; }
    /** @brief Check whether the player completed the level */
    bool HasWon() const { return won_; }
    /** @brief Check whether the final scoring period is active */
    bool IsInScoringPhase() const { return scoringPhase_; }
    /** @brief Get the time left in the final scoring period */
    float ScoringPhaseTimeLeft() const { return scoringPhaseTimeLeft_; }
    /** @brief Check whether the main menu is open */
    bool IsInMainMenu() const { return menuOpen_; }
    /** @brief Get the selected level's index */
    int SelectedLevelIndex() const { return currentLevelIndex_; }
    /** @brief Get the number of loaded levels */
    int LevelCount() const { return static_cast<int>(levelCatalog_.size()); }
    /** @brief Get the selected level name, or a message when no level is loaded */
    const std::string& SelectedLevelName() const {
        static const std::string noLevel = "No levels found";
        return levelCatalog_.empty() ? noLevel : levelCatalog_[currentLevelIndex_].name;
    }
    /** @brief Get the saved best score for the selected level */
    int BestScore() const;

private:
    void SetNotice(const std::string& message);
    void StartSelectedLevel();
    void ReturnToMenu();
    void ChangeMenuLevel(int direction);
    void LoadBestScores();
    void SaveBestScores() const;
    int FindStationInRange(const Minion& minion) const;
    bool HasVisitedStation(const Minion& minion, int stationIndex) const;
    bool VisitedEveryStation(const Minion& minion) const;
    int FindNextGreenWaypoint(CellPos from, const std::vector<CellPos>& visited) const;
    void UpdateMinion(Minion& minion, float deltaTime);
    void FinishRun();
    void PlaceBeacon(CellPos cell);
    void RemoveBeacon(CellPos cell);
    void HandlePanelClick(Vector2 mouse);
    void SpawnMinion();
    void UpdateSpawner(float deltaTime);
    void LoadLevelSolution();
    void SaveLevelSolution();

    std::vector<LevelDefinition> levelCatalog_;
    int currentLevelIndex_ = 0;
    std::vector<int> bestScores_;
    std::unique_ptr<Level> level_;
    std::vector<Minion> minions_;
    std::vector<Beacon> beacons_;
    std::vector<LevelSolution> solutions_;
    LevelSolution currentSolution_;
    GameStats stats_{};
    Notice notice_{};
    int selectedBeaconType_ = GreenBeaconType;
    int runBeaconCost_ = 0;
    bool running_ = true;
    bool menuOpen_ = true;
    bool started_ = false;
    bool spawnMinions_ = false;
    bool scoringPhase_ = false;
    bool paused_ = false;
    bool won_ = false;
    float spawnTimer_ = 0.0f;
    int scoringPhaseSpawned_ = 0;
    int scoringPhaseReturned_ = 0;
    bool bridgeWarningShown_ = false;
};
}
