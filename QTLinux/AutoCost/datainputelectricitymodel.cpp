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
    strHeaders = {
        "time",
        "KWH",
        "Price",
        "KWH",
        "Price",
        "KWH",
        "Price",
        "KWH",
        "Price"
    };
}

//---------------------------------------------------------------------------------------
//
//  DataInputElectricityModel class methods
//
//---------------------------------------------------------------------------------------
//---------------------------------------------------------------------------------------
//
//  columnAlignment
//
//---------------------------------------------------------------------------------------
Qt::Alignment DataInputElectricityModel::columnAlignment(int column) const
{
    switch (column)
    {
        case ElectricityDatatInputHour:
            return Qt::AlignHCenter | Qt::AlignVCenter;
        default:
            return Qt::AlignRight | Qt::AlignVCenter;
    }
}
