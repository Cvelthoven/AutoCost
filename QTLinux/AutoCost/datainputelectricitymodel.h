//---------------------------------------------------------------------------------------
//
//  Module: datainputelectricitymodel.h
//
//  Class DataInputElectricityModel manages in the data input dialog the electricity
//  data. Retrieves the price per time period during the load session
//
//  The default QT class QTableView handles the presentation
//
//---------------------------------------------------------------------------------------
#ifndef DATAINPUTELECTRICITYMODEL_H
#define DATAINPUTELECTRICITYMODEL_H

//---------------------------------------------------------------------------------------
//
//  Header files
//
//---------------------------------------------------------------------------------------
#include "tabledatamodel.h"
#include <QObject>

//---------------------------------------------------------------------------------------
//
//  Class DataInputElectricityModel definitions
//
//---------------------------------------------------------------------------------------
class DataInputElectricityModel : public TableDataModel
{
    Q_OBJECT
public:
    DataInputElectricityModel(QObject *parent =nullptr);
};

#endif // DATAINPUTELECTRICITYMODEL_H
