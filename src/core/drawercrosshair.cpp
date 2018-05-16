#include "drawercrosshair.h"

#include "coresettings.h"
#include "q2dviewer.h"
#include "logging.h"
#include "drawerline.h"
#include "mathtools.h"

#include <vtkCoordinate.h>
#include <vtkPropAssembly.h>

namespace dview {

DrawerCrossHair::DrawerCrossHair(QObject *parent)
: DrawerPrimitive(parent), m_vtkPropAssembly(nullptr)
{
    m_worldCoordinate = vtkCoordinate::New();
    m_worldCoordinate->SetCoordinateSystemToWorld();
    m_lineUp = new DrawerLine();
    m_lineUp->setCoordinateSystem(DisplayCoordinateSystem);
    m_lineUp->getVtkCoordinateObject()->SetReferenceCoordinate(m_worldCoordinate);
    m_lineDown = new DrawerLine();
    m_lineDown->setCoordinateSystem(DisplayCoordinateSystem);
    m_lineDown->getVtkCoordinateObject()->SetReferenceCoordinate(m_worldCoordinate);
    m_lineLeft = new DrawerLine();
    m_lineLeft->setCoordinateSystem(DisplayCoordinateSystem);
    m_lineLeft->getVtkCoordinateObject()->SetReferenceCoordinate(m_worldCoordinate);
    m_lineRight = new DrawerLine();
    m_lineRight->setCoordinateSystem(DisplayCoordinateSystem);
    m_lineRight->getVtkCoordinateObject()->SetReferenceCoordinate(m_worldCoordinate);
}

DrawerCrossHair::~DrawerCrossHair()
{
    emit dying(this);

    m_worldCoordinate->Delete();

    if (m_vtkPropAssembly)
    {
        m_vtkPropAssembly->Delete();
    }
}

void DrawerCrossHair::setCentrePoint(double x, double y, double z)
{
    Settings settings;
    double point1 = settings.getValue(CoreSettings::CrosshairInnerDiameter).toInt() / 2;
    double point2 = settings.getValue(CoreSettings::CrosshairOuterDiameter).toInt() / 2;

    m_centrePoint[0] = x;
    m_centrePoint[1] = y;
    m_centrePoint[2] = z;

    m_worldCoordinate->SetValue(x, y, z);

    
    m_lineUp->setFirstPoint(0, point1, 0);
    m_lineUp->setSecondPoint(0, point2, 0);

    
    m_lineDown->setFirstPoint(0, -point1, 0);
    m_lineDown->setSecondPoint(0, -point2, 0);

    
    m_lineLeft->setFirstPoint(-point1, 0, 0);
    m_lineLeft->setSecondPoint(-point2, 0, 0);

    
    m_lineRight->setFirstPoint(point1, 0, 0);
    m_lineRight->setSecondPoint(point2, 0, 0);

    emit changed();
}

vtkPropAssembly* DrawerCrossHair::getAsVtkPropAssembly()
{
    if (!m_vtkPropAssembly)
    {
        m_vtkPropAssembly = vtkPropAssembly::New();

        
        updateVtkActorProperties();

        m_vtkPropAssembly->AddPart(m_lineUp->getAsVtkProp());
        m_vtkPropAssembly->AddPart(m_lineDown->getAsVtkProp());
        m_vtkPropAssembly->AddPart(m_lineLeft->getAsVtkProp());
        m_vtkPropAssembly->AddPart(m_lineRight->getAsVtkProp());
    }
    return m_vtkPropAssembly;
}

vtkProp* DrawerCrossHair::getAsVtkProp()
{
    return (vtkProp*)getAsVtkPropAssembly();
}

void DrawerCrossHair::update()
{
    m_lineUp->update();
    m_lineDown->update();
    m_lineLeft->update();
    m_lineRight->update();
}

void DrawerCrossHair::updateVtkProp()
{
    if (m_vtkPropAssembly)
    {
        m_lineUp->update();
        m_lineDown->update();
        m_lineLeft->update();
        m_lineRight->update();

        this->setModified(false);
    }
    else
    {
        DEBUG_LOG("No es pot actualitzar la línia, ja que encara no s'ha creat!");
    }
}

void DrawerCrossHair::updateVtkActorProperties()
{
    m_lineUp->setLineWidth(2.0);
    m_lineDown->setLineWidth(2.0);
    m_lineLeft->setLineWidth(2.0);
    m_lineRight->setLineWidth(2.0);
}

double DrawerCrossHair::getDistanceToPoint(double *point3D, double closestPoint[3])
{
    closestPoint[0] = m_centrePoint[0];
    closestPoint[1] = m_centrePoint[1];
    closestPoint[2] = m_centrePoint[2];
    return MathTools::getDistance3D(m_centrePoint, point3D);
}

void DrawerCrossHair::getBounds(double bounds[6])
{
    
    bounds[0] = m_centrePoint[0];
    bounds[1] = m_centrePoint[0];
    bounds[2] = m_centrePoint[1];
    bounds[3] = m_centrePoint[1];
    bounds[4] = m_centrePoint[2];
    bounds[5] = m_centrePoint[2];
}

void DrawerCrossHair::setVisibility(bool visible)
{
    m_isVisible = visible;
    m_lineUp->setVisibility(visible);
    m_lineDown->setVisibility(visible);
    m_lineLeft->setVisibility(visible);
    m_lineRight->setVisibility(visible);
    emit changed();
}

}
