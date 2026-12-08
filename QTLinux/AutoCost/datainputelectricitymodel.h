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

    //-----------------------------------------------------------------------------------
    //
    //  Public methodes
    //
    void loadMegaElectricityData();

protected:
    //-----------------------------------------------------------------------------------
    //
    //  Subclasses override to customise alignment (default: right aligned)
    //
    virtual Qt::Alignment columnAlignment(int column) const;

private:

};

//---------------------------------------------------------------------------------------
//
//  Descriptive names for the electricity data input columns
//
enum ElectricityDataInputColumn
{
    ElectricityDatatInputHour = 0,
    ElectricityDatatInputKWh00,
    ElectricityDatatInputPrice00,
    ElectricityDatatInputKWh15,
    ElectricityDatatInputPrice15,
    ElectricityDatatInputKWh30,
    ElectricityDatatInputPrice30,
    ElectricityDatatInputKWh45,
    ElectricityDatatInputPrice45
};

#endif // DATAINPUTELECTRICITYMODEL_H
