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


//---------------------------------------------------------------------------------------
//
//  Class DataInputModel constructors and destructors
//
//---------------------------------------------------------------------------------------
DataInputModel::DataInputModel()
{

}

//---------------------------------------------------------------------------------------
//
//  Class DataInputModel methods
//
//---------------------------------------------------------------------------------------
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
