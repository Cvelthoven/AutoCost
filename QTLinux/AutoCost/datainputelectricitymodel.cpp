//---------------------------------------------------------------------------------------
//
//  Module: datainputelectricitymodel.cpp
//
//  Class DataInputElectricityModel manages in the data input dialog the electricity
//  data. Retrieves the price per time period during the load session
//
//  The default QT class QTableView handles the presentation
//
//---------------------------------------------------------------------------------------
#include "datainputelectricitymodel.h"

//---------------------------------------------------------------------------------------
//
//  Class DataInputElectricityModel constructors and destructors
//
//---------------------------------------------------------------------------------------
//
//  Default constructor and destructor
//
//---------------------------------------------------------------------------------------
DataInputElectricityModel::DataInputElectricityModel(QObject *parent)
    : TableDataModel(parent)
{

}

//---------------------------------------------------------------------------------------
//
//  DataInputElectricityModel class methods
//
//---------------------------------------------------------------------------------------
