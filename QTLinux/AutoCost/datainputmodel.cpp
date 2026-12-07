//---------------------------------------------------------------------------------------
//
//  Module: datainputmodel.h
//
//  Class DataInputModel handels the data from the class datainputdialog.
//  It stores the data into the database
//
//---------------------------------------------------------------------------------------
#include "datainputmodel.h"

//---------------------------------------------------------------------------------------
//
//  Not already defined in datainputmodel.h
//
#include "AutoCost.h"
#include "postgresqldb.h"

#include <QSqlError>
#include <QSqlQuery>

//---------------------------------------------------------------------------------------
//
//  Class DataInputModel constructors and destructors
//
//---------------------------------------------------------------------------------------
DataInputModel::DataInputModel()
{
    dRecordAmount = -999999;
    iRecordFrequency = -1;
    iRecordType = -1;
    qdRecordDate.currentDate();
    strRecordDescription = "";

}

//---------------------------------------------------------------------------------------
//
//  Class DataInputModel methods
//
//---------------------------------------------------------------------------------------
//---------------------------------------------------------------------------------------
//
//  DataInsterAcAutoCost
//
//  Insert data into table acAutoCost
//
//---------------------------------------------------------------------------------------
int DataInputModel::DataInsertAcAutoCost()
{
    //-----------------------------------------------------------------------------------
    //
    //  Check if database is open
    //
    QString strSqlError ="";
    auto &dbAppDb = PostGreSQLDB::instance();
    if (!dbAppDb.isOpen())
    {
        strSqlError = "Database is not open";
        return -1;
    }

    //-----------------------------------------------------------------------------------
    //
    //  Prepare query
    //
    QSqlQuery sqAutoCost(dbAppDb.database());
    if (!sqAutoCost.prepare(
            "INSERT INTO public.\"acAutoCost\" ("
            "\"RecordType\", "
            "\"Date\", "
            "\"Description\", "
            "\"TotalCost\", "
            "\"Frequency\") "
            "VALUES(?, ?, ?, ?, ?)"
            " RETURNING \"AutoCostRecID\""))
   {
        strSqlError = sqAutoCost.lastError().text();
        return -3;
    }

    sqAutoCost.addBindValue(iRecordType);
    sqAutoCost.addBindValue(qdRecordDate);
    sqAutoCost.addBindValue(strRecordDescription);
    sqAutoCost.addBindValue(dRecordAmount);
    sqAutoCost.addBindValue(iRecordFrequency);

    //-----------------------------------------------------------------------------------
    //
    //  Execute query and retrieve AutoCostRecID for possible acElectricity record
    //
    if (sqAutoCost.exec())
    {
        if (sqAutoCost.next())
        {
            iRecordIdInsert = sqAutoCost.value(0).toInt();
        }
        else
        {
            qDebug() << "No acAutoCostRecId returned. ";
        }
    }
    else
    {
        strSqlError = sqAutoCost.lastError().text();
        return -4;
    }
    sqAutoCost.finish();

    return 0;
}

//---------------------------------------------------------------------------------------
//
//  DataInsterAcElectricity
//
//  Insert data into table acElectricity
//
//---------------------------------------------------------------------------------------
int DataInputModel::DataInsertAcElectricity()
{
    //-----------------------------------------------------------------------------------
    //
    //  Check if database is open
    //
    QString strSqlError ="";
    auto &dbAppDb = PostGreSQLDB::instance();
    if (!dbAppDb.isOpen())
    {
        strSqlError = "Database is not open";
        return -1;
    }

    //-----------------------------------------------------------------------------------
    //
    //  Prepare query
    //
    QSqlQuery sqAutoCost(dbAppDb.database());
    if (!sqAutoCost.prepare(
            "INSERT INTO public.\"acElectricity\" ("
            "\"KmTotal\", "
            "\"KWhLoaded\", "
            "\"CapBatteryStart\", "
            "\"CapBatteryEnd\", "
            "\"StartTime\", "
            "\"AutoCostRecId\") "
            "VALUES(?, ?, ?, ?, ?, ?)"))
    {
        strSqlError = sqAutoCost.lastError().text();
        return -3;
    }

    sqAutoCost.addBindValue(iRecordKMTotal);
    sqAutoCost.addBindValue(dRecordKWhLoaded);
    sqAutoCost.addBindValue(iRecordCapBatteryStart);
    sqAutoCost.addBindValue(iRecordCapBatteryEnd);
    sqAutoCost.addBindValue(qtRecordTime);
    sqAutoCost.addBindValue(iRecordIdInsert);

    //-----------------------------------------------------------------------------------
    //
    //  Execute query and retrieve AutoCostRecID for possible acElectricity record
    //
    if (!sqAutoCost.exec())
    {
        strSqlError = sqAutoCost.lastError().text();
        return -4;
    }
    sqAutoCost.finish();

    return 0;
}

//---------------------------------------------------------------------------------------
//
//  dataToDatabase
//
//---------------------------------------------------------------------------------------
int DataInputModel::dataToDatabase()
{

    //-----------------------------------------------------------------------------------
    //
    //  Insert acAutoCost record
    //
    //
    if (DataInsertAcAutoCost() != 0)
    {
        return 1;
    }

    //-----------------------------------------------------------------------------------
    //
    //  Insert acElectricity record
    //
    if (iRecordType == CostRecElectricity)
    {
        if (DataInsertAcElectricity() != 0)
        {
            return 2;
        }
    }

    return 0;
}

//---------------------------------------------------------------------------------------
//
//  setDRecordAmount
//
//---------------------------------------------------------------------------------------
void DataInputModel::setDRecordAmount(double newDRecordAmount)
{
    dRecordAmount = newDRecordAmount;
}

//---------------------------------------------------------------------------------------
//
//  setDRecordKWhLoaded
//
//---------------------------------------------------------------------------------------
void DataInputModel::setDRecordKWhLoaded(double newDRecordKWhLoaded)
{
    dRecordKWhLoaded = newDRecordKWhLoaded;
}

//---------------------------------------------------------------------------------------
//
//  setIRecordCapBatteryEnd
//
//---------------------------------------------------------------------------------------
void DataInputModel::setIRecordCapBatteryEnd(int newIRecordCapBatteryEnd)
{
    iRecordCapBatteryEnd = newIRecordCapBatteryEnd;
}

//---------------------------------------------------------------------------------------
//
//  setIRecordCapBatteryStart
//
//---------------------------------------------------------------------------------------
void DataInputModel::setIRecordCapBatteryStart(int newIRecordCapBatteryStart)
{
    iRecordCapBatteryStart = newIRecordCapBatteryStart;
}

//---------------------------------------------------------------------------------------
//
//  setDRecordAmount
//
//---------------------------------------------------------------------------------------
void DataInputModel::setIRecordFrequency(int newIRecordFrequency)
{
    iRecordFrequency = newIRecordFrequency;
}

//---------------------------------------------------------------------------------------
//
//  setIRecordKMTotal
//
//---------------------------------------------------------------------------------------
void DataInputModel::setIRecordKMTotal(int newIRecordKMTotal)
{
    iRecordKMTotal = newIRecordKMTotal;
}

//---------------------------------------------------------------------------------------
//
//  setDRecordAmount
//
//---------------------------------------------------------------------------------------
void DataInputModel::setIRecordType(int newIRecordType)
{
    iRecordType = newIRecordType;
}

//---------------------------------------------------------------------------------------
//
//  setDRecordAmount
//
//---------------------------------------------------------------------------------------
void DataInputModel::setQdRecordDate(const QDate &newQdRecordDate)
{
    qdRecordDate = newQdRecordDate;
}

//---------------------------------------------------------------------------------------
//
//  setQtRecordTime
//
//---------------------------------------------------------------------------------------
void DataInputModel::setQtRecordTime(const QTime &newQtRecordTime)
{
    qtRecordTime = newQtRecordTime;
}

//---------------------------------------------------------------------------------------
//
//  setDRecordAmount
//
//---------------------------------------------------------------------------------------
void DataInputModel::setStrRecordDescription(const QString &newStrRecordDescription)
{
    strRecordDescription = newStrRecordDescription;
}
