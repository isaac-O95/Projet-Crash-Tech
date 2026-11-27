#define YEAR_DATA_H

typedef struct {
    int indemnes;
    int morts;
    int blessesGraves;
    int blessesLegers;
    int inconnus;
} StatsSeverite;

typedef struct {
    int nbAccidents;
    StatsSeverite severite;
} YearStats;
