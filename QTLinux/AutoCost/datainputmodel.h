//---------------------------------------------------------------------------------------
//
//  Module: datainputmodel.h
//
//  Class DataInputModel handels the data from the class datainputdialog.
//  It stores the data into the database
//
//---------------------------------------------------------------------------------------
#ifndef DATAINPUTMODEL_H
#define DATAINPUTMODEL_H

//---------------------------------------------------------------------------------------
//
//  Header files
//
//---------------------------------------------------------------------------------------
#include <QDate>
#include <QString>
#include <QTime>

//---------------------------------------------------------------------------------------
//
//  Class DataInputModel definitions
//
//---------------------------------------------------------------------------------------
class DataInputModel
{
public:
    DataInputModel();

    int dataToDatabase();
    void setDRecordAmount(double newDRecordAmount);
    void setIRecordKMTotal(int newIRecordKMTotal);
    void setDRecordKWhLoaded(double newDRecordKWhLoaded);
    void setIRecordCapBatteryEnd(int newIRecordCapBatteryEnd);
    void setIRecordCapBatteryStart(int newIRecordCapBatteryStart);
    void setIRecordFrequency(int newIRecordFrequency);
    void setIRecordType(int newIRecordType);
    void setQdRecordDate(const QDate &newQdRecordDate);
    void setQtRecordTime(const QTime &newQtRecordTime);
    void setStrRecordDescription(const QString &newStrRecordDescription);

private:
    int DataInsertAcAutoCost();
    int DataInsertAcElectricity();

    double
        dRecordAmount = -999999,
        dRecordKWhLoaded = -1;

    int
        iRecordCapBatteryEnd = -1,
        iRecordCapBatteryStart = -1,
        iRecordFrequency = -1,
        iRecordIdInsert = -1,
        iRecordKMTotal = -1,
        iRecordType = -1;

    QDate
        qdRecordDate;

    QString
        strRecordDescription = "";

    QTime
        qtRecordTime;

};

#endif // DATAINPUTMODEL_H
