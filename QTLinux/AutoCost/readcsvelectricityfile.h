//---------------------------------------------------------------------------------------
//
//  Module: readcsvelectricityfile.h
//
//  Class ReadCsvElectricityFile read the electricity csv file and breaks the lines
//  into the field values.
//  It doesn't store the data to the database only provides data
//
//---------------------------------------------------------------------------------------
#ifndef READCSVELECTRICITYFILE_H
#define READCSVELECTRICITYFILE_H

//---------------------------------------------------------------------------------------
//
//  Header files
//
//---------------------------------------------------------------------------------------
#include <QDateTime>
#include <QFile>
#include <QString>
#include <QTextStream>
#include <QVector>

//---------------------------------------------------------------------------------------
//
//  Structure of the electricity data record
//
struct ElectricityData
{
    QDate qdRecordDate;
    QTime qtRecordTime;
    double
        dUsedKWh,
        dReturnKWh,
        dMarketPrice,
        dDeliveryCost,
        dEnergyTax,
        dReductionEngeryTax,
        dFixedDeliveryCost,
        dNetworkCost;
};

//---------------------------------------------------------------------------------------
//
//  Class ReadCsvElectricityFile definitions
//
//---------------------------------------------------------------------------------------
class ReadCsvElectricityFile
{
public:
    ReadCsvElectricityFile();

    //-----------------------------------------------------------------------------------
    //
    //  Public methods
    //
    int getILineTotal() const;
    QDate getQdFirstRecordDate() const;
    QDate getQdLastRecordDate() const;
    int DataToDatabase();
    int ReadFile(QString *strFileName);

    int getIDbRecordsAdded() const;

    int getIDbRecordsFailed() const;

private:
    //-----------------------------------------------------------------------------------
    //
    //  Private methods
    //
    void ConvertLineToRecord(QString strInputLine);
    bool InsertElectricityRecord(const ElectricityData &ElecRecord,
                                 int iPeriodLength,
                                 QString &strSqlError);

    //-----------------------------------------------------------------------------------
    //
    //  Private variables
    //
    int
        iDbRecordsAdded = 0,
        iDbRecordsFailed = 0,
        iLineTotal = 0;

    QDate
        qdFirstRecordDate,
        qdLastRecordDate;

    QFile ElectricityDataFile;

    QTextStream ElectricityDataStream;

    QVector<ElectricityData> vedElectricityRecords;

};

#endif // READCSVELECTRICITYFILE_H