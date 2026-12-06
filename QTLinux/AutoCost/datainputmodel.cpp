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
//  dataToDatabase
//
//---------------------------------------------------------------------------------------
int DataInputModel::dataToDatabase()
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
        return 1;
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
        return 3;
    }

    sqAutoCost.addBindValue(iRecordType);
    sqAutoCost.addBindValue(qdRecordDate);
    sqAutoCost.addBindValue(strRecordDescription);
    sqAutoCost.addBindValue(dRecordAmount);
    sqAutoCost.addBindValue(iRecordFrequency);

    //-----------------------------------------------------------------------------------
    //
    //  Execute query
    //
    if (sqAutoCost.exec())
    {
        iRecordIdInsert = sqAutoCost.value(0).toInt();
    }
    else
    {
        strSqlError = sqAutoCost.lastError().text();
        return 4;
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
//  setDRecordAmount
//
//---------------------------------------------------------------------------------------
void DataInputModel::setIRecordFrequency(int newIRecordFrequency)
{
    iRecordFrequency = newIRecordFrequency;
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
//  setDRecordAmount
//
//---------------------------------------------------------------------------------------
void DataInputModel::setStrRecordDescription(const QString &newStrRecordDescription)
{
    strRecordDescription = newStrRecordDescription;
}
