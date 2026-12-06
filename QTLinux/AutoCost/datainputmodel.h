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
    void setIRecordFrequency(int newIRecordFrequency);
    void setIRecordType(int newIRecordType);
    void setQdRecordDate(const QDate &newQdRecordDate);
    void setStrRecordDescription(const QString &newStrRecordDescription);

private:
    double
        dRecordAmount = -999999;

    int
        iRecordFrequency = -1,
        iRecordIdInsert = -1,
        iRecordType = -1;

    QDate
        qdRecordDate;

    QString
        strRecordDescription = "";

};

#endif // DATAINPUTMODEL_H
