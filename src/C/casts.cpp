/*                         C A S T S . C P P
 * BRL-CAD
 *
 * Copyright (c) 2026 United States Government as represented by
 * the U.S. Army Research Laboratory.
 *
 * This library is free software; you can redistribute it and/or
 * modify it under the terms of the GNU Lesser General Public License
 * version 2.1 as published by the Free Software Foundation.
 *
 * This library is distributed in the hope that it will be useful, but
 * WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 * Lesser General Public License for more details.
 *
 * You should have received a copy of the GNU Lesser General Public
 * License along with this file; see the file named COPYING for more
 * information.
 */
/** @file casts.h
 *
 *  BRL-CAD core simplified C interface:
 *      implements helper functions to cast void* handles to the correct C++ class
 */

#include <cstring>

#include "bu/log.h"

#include "casts.h"


using namespace BRLCAD;


BrlData* CastHandle
(
    BrlHandle handle
) {
    BrlData* ret = nullptr;

    if (handle != nullptr) {
        const char* handleMagic = handle->Magic();

        if ((handleMagic == Vector2DMagic) ||
            (handleMagic == Vector3DMagic) ||
            (handleMagic == VectorListMagic) ||
            (handleMagic == VectorListElementMagic) ||
            (handleMagic == VectorListPointDrawMagic) ||
            (handleMagic == VectorListPointSizeMagic) ||
            (handleMagic == VectorListLineMoveMagic) ||
            (handleMagic == VectorListLineDrawMagic) ||
            (handleMagic == VectorListLineWidthMagic) ||
            (handleMagic == VectorListTriangleStartMagic) ||
            (handleMagic == VectorListTriangleMoveMagic) ||
            (handleMagic == VectorListTriangleDrawMagic) ||
            (handleMagic == VectorListTriangleEndMagic) ||
            (handleMagic == VectorListTriangleVertexNormalMagic) ||
            (handleMagic == VectorListPolygonStartMagic) ||
            (handleMagic == VectorListPolygonMoveMagic) ||
            (handleMagic == VectorListPolygonDrawMagic) ||
            (handleMagic == VectorListPolygonEndMagic) ||
            (handleMagic == VectorListPolygonVertexNormalMagic) ||
            (handleMagic == VectorListDisplaySpaceMagic) ||
            (handleMagic == VectorListModelSpaceMagic) ||
            (handleMagic == ConstDatabaseMagic) ||
            (handleMagic == FileDatabaseMagic) ||
            (handleMagic == MemoryDatabaseMagic) ||
            (handleMagic == ObjectMagic) ||
            (handleMagic == ObjectAttributeIteratorMagic) ||
            (handleMagic == Arb8Magic) ||
            (handleMagic == BagOfTrianglesMagic) ||
            (handleMagic == BagOfTrianglesFaceMagic) ||
            (handleMagic == CombinationMagic) ||
            (handleMagic == CombinationTreeNodeMagic) ||
            (handleMagic == ConeMagic) ||
            (handleMagic == EllipsoidMagic) ||
            (handleMagic == EllipticalTorusMagic) ||
            (handleMagic == HalfspaceMagic) ||
            (handleMagic == HyperbolicCylinderMagic) ||
            (handleMagic == HyperboloidMagic) ||
            (handleMagic == NonManifoldGeometryMagic) ||
            (handleMagic == NonManifoldGeometryVertexMagic) ||
            (handleMagic == NonManifoldGeometryEdgeMagic) ||
            (handleMagic == NonManifoldGeometryLoopMagic) ||
            (handleMagic == NonManifoldGeometryFaceMagic) ||
            (handleMagic == NonManifoldGeometryShellMagic) ||
            (handleMagic == NonManifoldGeometryRegionMagic) ||
            (handleMagic == NonManifoldGeometryRegionIteratorMagic) ||
            (handleMagic == ParabolicCylinderMagic) ||
            (handleMagic == ParaboloidMagic) ||
            (handleMagic == ParticleMagic) ||
            (handleMagic == PipeMagic) ||
            (handleMagic == PipeControlPointMagic) ||
            (handleMagic == SketchMagic) ||
            (handleMagic == SketchSegmentMagic) ||
            (handleMagic == SketchLineMagic) ||
            (handleMagic == SketchCircularArcMagic) ||
            (handleMagic == SketchNurbMagic) ||
            (handleMagic == SketchBezierMagic) ||
            (handleMagic == SphereMagic) ||
            (handleMagic == TorusMagic) ||
            (handleMagic == UnknownMagic))
            ret = handle;
        else
            bu_log("CastHandle: invalid handle");
    }

    return ret;
}


Vector2D* CastVector2D
(
    BrlHandle handle
) {
    Vector2D* ret = nullptr;

    if (handle != nullptr) {
        const char* handleMagic = handle->Magic();

        if (handleMagic == Vector2DMagic)
            ret = &static_cast<Vector2DData*>(handle)->Value();
        else
            bu_log("CastVector2D: wrong handle");
    }

    return ret;
}


Vector3D* CastVector3D
(
    BrlHandle handle
) {
    Vector3D* ret = nullptr;

    if (handle != nullptr) {
        const char* handleMagic = handle->Magic();

        if (handleMagic == Vector3DMagic)
            ret = &static_cast<Vector3DData*>(handle)->Value();
        else
            bu_log("CastVector3D: wrong handle");
    }

    return ret;
}


VectorList* CastVectorList
(
    BrlHandle handle
) {
    VectorList* ret = nullptr;

    if (handle != nullptr) {
        const char* handleMagic = handle->Magic();

        if (handleMagic == VectorListMagic)
            ret = static_cast<VectorListData*>(handle)->Pointer();
        else
            bu_log("CastVectorList: wrong handle");
    }

    return ret;
}


VectorList::Element* CastVectorListElement
(
    BrlHandle handle
) {
    VectorList::Element* ret = nullptr;

    if (handle != nullptr) {
        const char* magic = handle->Magic();

        if (magic == VectorListElementMagic)
            ret = static_cast<VectorListElementData*>(handle)->Value();
        else if (magic == VectorListPointDrawMagic)
            ret = static_cast<VectorListPointDrawData*>(handle)->Value();
        else if (magic == VectorListPointSizeMagic)
            ret = static_cast<VectorListPointSizeData*>(handle)->Value();
        else if (magic == VectorListLineMoveMagic)
            ret = static_cast<VectorListLineMoveData*>(handle)->Value();
        else if (magic == VectorListLineDrawMagic)
            ret = static_cast<VectorListLineDrawData*>(handle)->Value();
        else if (magic == VectorListLineWidthMagic)
            ret = static_cast<VectorListLineWidthData*>(handle)->Value();
        else if (magic == VectorListTriangleStartMagic)
            ret = static_cast<VectorListTriangleStartData*>(handle)->Value();
        else if (magic == VectorListTriangleMoveMagic)
            ret = static_cast<VectorListTriangleMoveData*>(handle)->Value();
        else if (magic == VectorListTriangleDrawMagic)
            ret = static_cast<VectorListTriangleDrawData*>(handle)->Value();
        else if (magic == VectorListTriangleEndMagic)
            ret = static_cast<VectorListTriangleEndData*>(handle)->Value();
        else if (magic == VectorListTriangleVertexNormalMagic)
            ret = static_cast<VectorListTriangleVertexNormalData*>(handle)->Value();
        else if (magic == VectorListPolygonStartMagic)
            ret = static_cast<VectorListPolygonStartData*>(handle)->Value();
        else if (magic == VectorListPolygonMoveMagic)
            ret = static_cast<VectorListPolygonMoveData*>(handle)->Value();
        else if (magic == VectorListPolygonDrawMagic)
            ret = static_cast<VectorListPolygonDrawData*>(handle)->Value();
        else if (magic == VectorListPolygonEndMagic)
            ret = static_cast<VectorListPolygonEndData*>(handle)->Value();
        else if (magic == VectorListPolygonVertexNormalMagic)
            ret = static_cast<VectorListPolygonVertexNormalData*>(handle)->Value();
        else if (magic == VectorListDisplaySpaceMagic)
            ret = static_cast<VectorListDisplaySpaceData*>(handle)->Value();
        else if (magic == VectorListModelSpaceMagic)
            ret = static_cast<VectorListModelSpaceData*>(handle)->Value();
        else
            bu_log("CastVectorListElement: wrong handle");
    }

    return ret;
}


VectorList::PointDraw* CastVectorListPointDraw
(
    BrlHandle handle
) {
    VectorList::PointDraw* ret = nullptr;

    if (handle != nullptr) {
        if (handle->Magic() == VectorListPointDrawMagic)
            ret = static_cast<VectorListPointDrawData*>(handle)->Value();
        else
            bu_log("CastVectorListPointDraw: wrong handle");
    }

    return ret;
}


VectorList::PointSize* CastVectorListPointSize
(
    BrlHandle handle
) {
    VectorList::PointSize* ret = nullptr;

    if (handle != nullptr) {
        if (handle->Magic() == VectorListPointSizeMagic)
            ret = static_cast<VectorListPointSizeData*>(handle)->Value();
        else
            bu_log("CastVectorListPointSize: wrong handle");
    }

    return ret;
}


VectorList::LineMove* CastVectorListLineMove
(
    BrlHandle handle
) {
    VectorList::LineMove* ret = nullptr;

    if (handle != nullptr) {
        if (handle->Magic() == VectorListLineMoveMagic)
            ret = static_cast<VectorListLineMoveData*>(handle)->Value();
        else
            bu_log("CastVectorListLineMove: wrong handle");
    }

    return ret;
}


VectorList::LineDraw* CastVectorListLineDraw
(
    BrlHandle handle
) {
    VectorList::LineDraw* ret = nullptr;

    if (handle != nullptr) {
        if (handle->Magic() == VectorListLineDrawMagic)
            ret = static_cast<VectorListLineDrawData*>(handle)->Value();
        else
            bu_log("CastVectorListLineDraw: wrong handle");
    }

    return ret;
}


VectorList::LineWidth* CastVectorListLineWidth
(
    BrlHandle handle
) {
    VectorList::LineWidth* ret = nullptr;

    if (handle != nullptr) {
        if (handle->Magic() == VectorListLineWidthMagic)
            ret = static_cast<VectorListLineWidthData*>(handle)->Value();
        else
            bu_log("CastVectorListLineWidth: wrong handle");
    }

    return ret;
}


VectorList::TriangleStart* CastVectorListTriangleStart
(
    BrlHandle handle
) {
    VectorList::TriangleStart* ret = nullptr;

    if (handle != nullptr) {
        if (handle->Magic() == VectorListTriangleStartMagic)
            ret = static_cast<VectorListTriangleStartData*>(handle)->Value();
        else
            bu_log("CastVectorListTriangleStart: wrong handle");
    }

    return ret;
}


VectorList::TriangleMove* CastVectorListTriangleMove
(
    BrlHandle handle
) {
    VectorList::TriangleMove* ret = nullptr;

    if (handle != nullptr) {
        if (handle->Magic() == VectorListTriangleMoveMagic)
            ret = static_cast<VectorListTriangleMoveData*>(handle)->Value();
        else
            bu_log("CastVectorListTriangleMove: wrong handle");
    }

    return ret;
}


VectorList::TriangleDraw* CastVectorListTriangleDraw
(
    BrlHandle handle
) {
    VectorList::TriangleDraw* ret = nullptr;

    if (handle != nullptr) {
        if (handle->Magic() == VectorListTriangleDrawMagic)
            ret = static_cast<VectorListTriangleDrawData*>(handle)->Value();
        else
            bu_log("CastVectorListTriangleDraw: wrong handle");
    }

    return ret;
}


VectorList::TriangleEnd* CastVectorListTriangleEnd
(
    BrlHandle handle
) {
    VectorList::TriangleEnd* ret = nullptr;

    if (handle != nullptr) {
        if (handle->Magic() == VectorListTriangleEndMagic)
            ret = static_cast<VectorListTriangleEndData*>(handle)->Value();
        else
            bu_log("CastVectorListTriangleEnd: wrong handle");
    }

    return ret;
}


VectorList::TriangleVertexNormal* CastVectorListTriangleVertexNormal
(
    BrlHandle handle
) {
    VectorList::TriangleVertexNormal* ret = nullptr;

    if (handle != nullptr) {
        if (handle->Magic() == VectorListTriangleVertexNormalMagic)
            ret = static_cast<VectorListTriangleVertexNormalData*>(handle)->Value();
        else
            bu_log("CastVectorListTriangleVertexNormal: wrong handle");
    }

    return ret;
}


VectorList::PolygonStart* CastVectorListPolygonStart
(
    BrlHandle handle
) {
    VectorList::PolygonStart* ret = nullptr;

    if (handle != nullptr) {
        if (handle->Magic() == VectorListPolygonStartMagic)
            ret = static_cast<VectorListPolygonStartData*>(handle)->Value();
        else
            bu_log("CastVectorListPolygonStart: wrong handle");
    }

    return ret;
}


VectorList::PolygonMove* CastVectorListPolygonMove
(
    BrlHandle handle
) {
    VectorList::PolygonMove* ret = nullptr;

    if (handle != nullptr) {
        if (handle->Magic() == VectorListPolygonMoveMagic)
            ret = static_cast<VectorListPolygonMoveData*>(handle)->Value();
        else
            bu_log("CastVectorListPolygonMove: wrong handle");
    }

    return ret;
}


VectorList::PolygonDraw* CastVectorListPolygonDraw
(
    BrlHandle handle
) {
    VectorList::PolygonDraw* ret = nullptr;

    if (handle != nullptr) {
        if (handle->Magic() == VectorListPolygonDrawMagic)
            ret = static_cast<VectorListPolygonDrawData*>(handle)->Value();
        else
            bu_log("CastVectorListPolygonDraw: wrong handle");
    }

    return ret;
}


VectorList::PolygonEnd* CastVectorListPolygonEnd
(
    BrlHandle handle
) {
    VectorList::PolygonEnd* ret = nullptr;

    if (handle != nullptr) {
        if (handle->Magic() == VectorListPolygonEndMagic)
            ret = static_cast<VectorListPolygonEndData*>(handle)->Value();
        else
            bu_log("CastVectorListPolygonEnd: wrong handle");
    }

    return ret;
}


VectorList::PolygonVertexNormal* CastVectorListPolygonVertexNormal
(
    BrlHandle handle
) {
    VectorList::PolygonVertexNormal* ret = nullptr;

    if (handle != nullptr) {
        if (handle->Magic() == VectorListPolygonVertexNormalMagic)
            ret = static_cast<VectorListPolygonVertexNormalData*>(handle)->Value();
        else
            bu_log("CastVectorListPolygonVertexNormal: wrong handle");
    }

    return ret;
}


VectorList::DisplaySpace* CastVectorListDisplaySpace
(
    BrlHandle handle
) {
    VectorList::DisplaySpace* ret = nullptr;

    if (handle != nullptr) {
        if (handle->Magic() == VectorListDisplaySpaceMagic)
            ret = static_cast<VectorListDisplaySpaceData*>(handle)->Value();
        else
            bu_log("CastVectorListDisplaySpace: wrong handle");
    }

    return ret;
}


VectorList::ModelSpace* CastVectorListModelSpace
(
    BrlHandle handle
) {
    VectorList::ModelSpace* ret = nullptr;

    if (handle != nullptr) {
        if (handle->Magic() == VectorListModelSpaceMagic)
            ret = static_cast<VectorListModelSpaceData*>(handle)->Value();
        else
            bu_log("CastVectorListModelSpace: wrong handle");
    }

    return ret;
}


ConstDatabase* CastConstDatabase
(
    BrlHandle handle
) {
    ConstDatabase* ret = nullptr;

    if (handle != nullptr) {
        const char* handleMagic = handle->Magic();

        if (handleMagic == ConstDatabaseMagic)
            ret = static_cast<ConstDatabaseData*>(handle)->Pointer();
        else if (handleMagic == FileDatabaseMagic)
            ret = static_cast<FileDatabaseData*>(handle)->Pointer();
        else if (handleMagic == MemoryDatabaseMagic)
            ret = static_cast<MemoryDatabaseData*>(handle)->Pointer();
        else
            bu_log("CastConstDatabase: wrong handle");
    }

    return ret;
}


Database* CastDatabase
(
    BrlHandle handle
) {
    Database* ret = nullptr;

    if (handle != nullptr) {
        const char* handleMagic = handle->Magic();

        if (handleMagic == FileDatabaseMagic)
            ret = static_cast<FileDatabaseData*>(handle)->Pointer();
        else if (handleMagic == MemoryDatabaseMagic)
            ret = static_cast<MemoryDatabaseData*>(handle)->Pointer();
        else
            bu_log("CastDatabase: wrong handle or read-only database");
    }

    return ret;
}


FileDatabase* CastFileDatabase
(
    BrlHandle handle
) {
    FileDatabase* ret = nullptr;

    if (handle != nullptr) {
        const char* handleMagic = handle->Magic();

        if (handleMagic == FileDatabaseMagic)
            ret = static_cast<FileDatabaseData*>(handle)->Pointer();
        else
            bu_log("CastFileDatabase: wrong handle or read-only database");
    }

    return ret;
}


MemoryDatabase* CastMemoryDatabase
(
    BrlHandle handle
) {
    MemoryDatabase* ret = nullptr;

    if (handle != nullptr) {
        const char* handleMagic = handle->Magic();

        if (handleMagic == MemoryDatabaseMagic)
            ret = static_cast<MemoryDatabaseData*>(handle)->Pointer();
        else
            bu_log("CastMemoryDatabase: wrong handle or read-only database");
    }

    return ret;
}


Object* CastObject
(
    BrlHandle handle
) {
    Object* ret = nullptr;

    if (handle != nullptr) {
        const char* handleMagic = handle->Magic();

        if (handleMagic == ObjectMagic)
            ret = static_cast<ObjectData*>(handle)->Pointer();
        else if (handleMagic == Arb8Magic)
            ret = static_cast<Arb8Data*>(handle)->Pointer();
        else if (handleMagic == BagOfTrianglesMagic)
            ret = static_cast<BagOfTrianglesData*>(handle)->Pointer();
        else if (handleMagic == CombinationMagic)
            ret = static_cast<CombinationData*>(handle)->Pointer();
        else if (handleMagic == ConeMagic)
            ret = static_cast<ConeData*>(handle)->Pointer();
        else if (handleMagic == EllipsoidMagic)
            ret = static_cast<EllipsoidData*>(handle)->Pointer();
        else if (handleMagic == EllipticalTorusMagic)
            ret = static_cast<EllipticalTorusData*>(handle)->Pointer();
        else if (handleMagic == HalfspaceMagic)
            ret = static_cast<HalfspaceData*>(handle)->Pointer();
        else if (handleMagic == HyperbolicCylinderMagic)
            ret = static_cast<HyperbolicCylinderData*>(handle)->Pointer();
        else if (handleMagic == HyperboloidMagic)
            ret = static_cast<HyperboloidData*>(handle)->Pointer();
        else if (handleMagic == NonManifoldGeometryMagic)
            ret = static_cast<NonManifoldGeometryData*>(handle)->Pointer();
            else if (handleMagic == ParabolicCylinderMagic)
        ret = static_cast<ParabolicCylinderData*>(handle)->Pointer();
        else if (handleMagic == ParaboloidMagic)
            ret = static_cast<ParaboloidData*>(handle)->Pointer();
        else if (handleMagic == ParticleMagic)
            ret = static_cast<ParticleData*>(handle)->Pointer();
                else if (handleMagic == PipeMagic)
            ret = static_cast<PipeData*>(handle)->Pointer();
        else if (handleMagic == SketchMagic)
            ret = static_cast<SketchData*>(handle)->Pointer();
        else if (handleMagic == SphereMagic)
            ret = static_cast<SphereData*>(handle)->Pointer();
        else if (handleMagic == TorusMagic)
            ret = static_cast<TorusData*>(handle)->Pointer();
            else if (handleMagic == UnknownMagic)
        ret = static_cast<UnknownData*>(handle)->Pointer();
        else
            bu_log("CastObject: wrong handle");
    }

    return ret;
}


Object::AttributeIterator* CastObjectAttributeIterator
(
    BrlHandle handle
) {
    Object::AttributeIterator* ret = nullptr;

    if (handle != nullptr) {
        const char* handleMagic = handle->Magic();

        if (handleMagic == ObjectAttributeIteratorMagic)
            ret = &static_cast<ObjectAttributeIteratorData*>(handle)->Value();
        else
            bu_log("CastObjectAttributeIterator: wrong handle");
    }

    return ret;
}


BrlObject DowncastObject
(
    Object* object
) {
    BrlObject ret = nullptr;

    if (object != nullptr) {
        const char* typeName = object->Type();

        if (typeName == Arb8::ClassName())
            ret = new Arb8Data(static_cast<Arb8*>(object));
        else if (typeName == BagOfTriangles::ClassName())
            ret = new BagOfTrianglesData(static_cast<BagOfTriangles*>(object));
        else if (typeName == Combination::ClassName())
            ret = new CombinationData(static_cast<Combination*>(object));
        else if (typeName == Cone::ClassName())
            ret = new ConeData(static_cast<Cone*>(object));
        else if (typeName == Ellipsoid::ClassName())
            ret = new EllipsoidData(static_cast<Ellipsoid*>(object));
        else if (typeName == EllipticalTorus::ClassName())
            ret = new EllipticalTorusData(static_cast<EllipticalTorus*>(object));
        else if (typeName == Halfspace::ClassName())
            ret = new HalfspaceData(static_cast<Halfspace*>(object));
        else if (typeName == HyperbolicCylinder::ClassName())
            ret = new HyperbolicCylinderData(static_cast<HyperbolicCylinder*>(object));
        else if (typeName == Hyperboloid::ClassName())
            ret = new HyperboloidData(static_cast<Hyperboloid*>(object));
        else if (typeName == NonManifoldGeometry::ClassName())
            ret = new NonManifoldGeometryData(static_cast<NonManifoldGeometry*>(object));
        else if (typeName == Paraboloid::ClassName())
            ret = new ParaboloidData(static_cast<Paraboloid*>(object));
        else if (typeName == Particle::ClassName())
            ret = new ParticleData(static_cast<Particle*>(object));
        else if (typeName == Sphere::ClassName())
            ret = new SphereData(static_cast<Sphere*>(object));
        else if (typeName == Torus::ClassName())
            ret = new TorusData(static_cast<Torus*>(object));
        else if (typeName == Unknown::ClassName())
            ret = new UnknownData(static_cast<Unknown*>(object));
        else if (typeName == ParabolicCylinder::ClassName())
            ret = new ParabolicCylinderData(static_cast<ParabolicCylinder*>(object));
        else if (typeName == Pipe::ClassName())
            ret = new PipeData(static_cast<Pipe*>(object));
        else if (typeName == Sketch::ClassName())
            ret = new SketchData(static_cast<Sketch*>(object));
        else
            // Fallback for types not explicitly wrapped or unknown
            ret = new ObjectData(object);
    }

    return ret;
}


Arb8* CastArb8
(
    BrlHandle handle
) {
    Arb8* ret = nullptr;

    if (handle != nullptr) {
        const char* handleMagic = handle->Magic();

        if (handleMagic == Arb8Magic)
            ret = static_cast<Arb8Data*>(handle)->Pointer();
        else
            bu_log("CastArb8: wrong handle");
    }

    return ret;
}


BagOfTriangles* CastBagOfTriangles
(
    BrlHandle handle
) {
    BagOfTriangles* ret = nullptr;

    if (handle != nullptr) {
        const char* handleMagic = handle->Magic();

        if (handleMagic == BagOfTrianglesMagic)
            ret = static_cast<BagOfTrianglesData*>(handle)->Pointer();
        else
            bu_log("CastBagOfTriangles: wrong handle");
    }

    return ret;
}


BagOfTriangles::Face* CastBagOfTrianglesFace
(
    BrlHandle handle
) {
    BagOfTriangles::Face* ret = nullptr;

    if (handle != nullptr) {
        const char* handleMagic = handle->Magic();

        if (handleMagic == BagOfTrianglesFaceMagic)
            ret = &static_cast<BagOfTrianglesFaceData*>(handle)->Value();
        else
            bu_log("CastBagOfTrianglesFace: wrong handle");
    }

    return ret;
}


Combination* CastCombination
(
    BrlHandle handle
) {
    Combination* ret = nullptr;

    if (handle != nullptr) {
        const char* handleMagic = handle->Magic();

        if (handleMagic == CombinationMagic)
            ret = static_cast<CombinationData*>(handle)->Pointer();
        else
            bu_log("CastCombination: wrong handle");
    }

    return ret;
}


Combination::TreeNode* CastCombinationTreeNode
(
    BrlHandle handle
) {
    Combination::TreeNode* ret = nullptr;

    if (handle != nullptr) {
        const char* handleMagic = handle->Magic();

        if (handleMagic == CombinationTreeNodeMagic)
            ret = &static_cast<CombinationTreeNodeData*>(handle)->Value();
        else
            bu_log("CastCombinationTreeNode: wrong handle");
    }

    return ret;
}


Cone* CastCone
(
    BrlHandle handle
) {
    Cone* ret = nullptr;

    if (handle != nullptr) {
        const char* handleMagic = handle->Magic();

        if (handleMagic == ConeMagic)
            ret = static_cast<ConeData*>(handle)->Pointer();
        else
            bu_log("CastCone: wrong handle");
    }

    return ret;
}


Ellipsoid* CastEllipsoid
(
    BrlHandle handle
) {
    Ellipsoid* ret = nullptr;

    if (handle != nullptr) {
        const char* handleMagic = handle->Magic();

        if (handleMagic == EllipsoidMagic)
            ret = static_cast<EllipsoidData*>(handle)->Pointer();
        else
            bu_log("CastEllipsoid: wrong handle");
    }

    return ret;
}


EllipticalTorus* CastEllipticalTorus
(
    BrlHandle handle
) {
    EllipticalTorus* ret = nullptr;

    if (handle != nullptr) {
        const char* handleMagic = handle->Magic();

        if (handleMagic == EllipticalTorusMagic)
            ret = static_cast<EllipticalTorusData*>(handle)->Pointer();
        else
            bu_log("CastEllipticalTorus: wrong handle");
    }

    return ret;
}


Halfspace* CastHalfspace
(
    BrlHandle handle
) {
    Halfspace* ret = nullptr;

    if (handle != nullptr) {
        const char* handleMagic = handle->Magic();

        if (handleMagic == HalfspaceMagic)
            ret = static_cast<HalfspaceData*>(handle)->Pointer();
        else
            bu_log("CastHalfspace: wrong handle");
    }

    return ret;
}


HyperbolicCylinder* CastHyperbolicCylinder
(
    BrlHandle handle
) {
    HyperbolicCylinder* ret = nullptr;

    if (handle != nullptr) {
        const char* handleMagic = handle->Magic();

        if (handleMagic == HyperbolicCylinderMagic)
            ret = static_cast<HyperbolicCylinderData*>(handle)->Pointer();
        else
            bu_log("CastHyperbolicCylinder: wrong handle");
    }

    return ret;
}


Hyperboloid* CastHyperboloid
(
    BrlHandle handle
) {
    Hyperboloid* ret = nullptr;

    if (handle != nullptr) {
        const char* handleMagic = handle->Magic();

        if (handleMagic == HyperboloidMagic)
            ret = static_cast<HyperboloidData*>(handle)->Pointer();
        else
            bu_log("CastHyperboloid: wrong handle");
    }

    return ret;
}


NonManifoldGeometry* CastNonManifoldGeometry
(
    BrlHandle handle
) {
    NonManifoldGeometry* ret = nullptr;

    if (handle != nullptr) {
        const char* handleMagic = handle->Magic();

        if (handleMagic == NonManifoldGeometryMagic)
            ret = static_cast<NonManifoldGeometryData*>(handle)->Pointer();
        else
            bu_log("CastNonManifoldGeometry: wrong handle");
    }

    return ret;
}


NonManifoldGeometry::Vertex* CastNonManifoldGeometryVertex
(
    BrlHandle handle
) {
    NonManifoldGeometry::Vertex* ret = nullptr;

    if (handle != nullptr) {
        const char* handleMagic = handle->Magic();

        if (handleMagic == NonManifoldGeometryVertexMagic)
            ret = &static_cast<NonManifoldGeometryVertexData*>(handle)->Value();
        else
            bu_log("CastNonManifoldGeometryVertex: wrong handle");
    }

    return ret;
}


NonManifoldGeometry::Edge* CastNonManifoldGeometryEdge
(
    BrlHandle handle
) {
    NonManifoldGeometry::Edge* ret = nullptr;

    if (handle != nullptr) {
        const char* handleMagic = handle->Magic();

        if (handleMagic == NonManifoldGeometryEdgeMagic)
            ret = &static_cast<NonManifoldGeometryEdgeData*>(handle)->Value();
        else
            bu_log("CastNonManifoldGeometryEdge: wrong handle");
    }

    return ret;
}


NonManifoldGeometry::Loop* CastNonManifoldGeometryLoop
(
    BrlHandle handle
) {
    NonManifoldGeometry::Loop* ret = nullptr;

    if (handle != nullptr) {
        const char* handleMagic = handle->Magic();

        if (handleMagic == NonManifoldGeometryLoopMagic)
            ret = &static_cast<NonManifoldGeometryLoopData*>(handle)->Value();
        else
            bu_log("CastNonManifoldGeometryLoop: wrong handle");
    }

    return ret;
}


NonManifoldGeometry::Face* CastNonManifoldGeometryFace
(
    BrlHandle handle
) {
    NonManifoldGeometry::Face* ret = nullptr;

    if (handle != nullptr) {
        const char* handleMagic = handle->Magic();

        if (handleMagic == NonManifoldGeometryFaceMagic)
            ret = &static_cast<NonManifoldGeometryFaceData*>(handle)->Value();
        else
            bu_log("CastNonManifoldGeometryFace: wrong handle");
    }

    return ret;
}


NonManifoldGeometry::Shell* CastNonManifoldGeometryShell
(
    BrlHandle handle
) {
    NonManifoldGeometry::Shell* ret = nullptr;

    if (handle != nullptr) {
        const char* handleMagic = handle->Magic();

        if (handleMagic == NonManifoldGeometryShellMagic)
            ret = &static_cast<NonManifoldGeometryShellData*>(handle)->Value();
        else
            bu_log("CastNonManifoldGeometryShell: wrong handle");
    }

    return ret;
}


NonManifoldGeometry::Region* CastNonManifoldGeometryRegion
(
    BrlHandle handle
) {
    NonManifoldGeometry::Region* ret = nullptr;

    if (handle != nullptr) {
        const char* handleMagic = handle->Magic();

        if (handleMagic == NonManifoldGeometryRegionMagic)
            ret = &static_cast<NonManifoldGeometryRegionData*>(handle)->Value();
        else
            bu_log("CastNonManifoldGeometryRegion: wrong handle");
    }

    return ret;
}


NonManifoldGeometry::RegionIterator* CastNonManifoldGeometryRegionIterator
(
    BrlHandle handle
) {
    NonManifoldGeometry::RegionIterator* ret = nullptr;

    if (handle != nullptr) {
        const char* handleMagic = handle->Magic();

        if (handleMagic == NonManifoldGeometryRegionIteratorMagic)
            ret = &static_cast<NonManifoldGeometryRegionIteratorData*>(handle)->Value();
        else
            bu_log("CastNonManifoldGeometryRegionIterator: wrong handle");
    }

    return ret;
}


ParabolicCylinder* CastParabolicCylinder
(
    BrlHandle handle
) {
    ParabolicCylinder* ret = nullptr;

    if (handle != nullptr) {
        if (handle->Magic() == ParabolicCylinderMagic)
            ret = static_cast<ParabolicCylinderData*>(handle)->Pointer();
        else
            bu_log("CastParabolicCylinder: wrong handle");
    }

    return ret;
}


Paraboloid* CastParaboloid
(
    BrlHandle handle
) {
    Paraboloid* ret = nullptr;

    if (handle != nullptr) {
        const char* handleMagic = handle->Magic();

        if (handleMagic == ParaboloidMagic)
            ret = static_cast<ParaboloidData*>(handle)->Pointer();
        else
            bu_log("CastParaboloid: wrong handle");
    }

    return ret;
}


Particle* CastParticle
(
    BrlHandle handle
) {
    Particle* ret = nullptr;

    if (handle != nullptr) {
        const char* handleMagic = handle->Magic();

        if (handleMagic == ParticleMagic)
            ret = static_cast<ParticleData*>(handle)->Pointer();
        else
            bu_log("CastParticle: wrong handle");
    }

    return ret;
}


Pipe* CastPipe
(
    BrlHandle handle
) {
    Pipe* ret = nullptr;

    if (handle != nullptr) {
        if (handle->Magic() == PipeMagic)
            ret = static_cast<PipeData*>(handle)->Pointer();
        else
            bu_log("CastPipe: wrong handle");
    }

    return ret;
}


Pipe::ControlPoint* CastPipeControlPoint
(
    BrlHandle handle
) {
    Pipe::ControlPoint* ret = nullptr;

    if (handle != nullptr) {
        if (handle->Magic() == PipeControlPointMagic)
            ret = &(static_cast<PipeControlPointData*>(handle)->Value());
        else
            bu_log("CastPipeControlPoint: wrong handle");
    }

    return ret;
}


Sketch* CastSketch
(
    BrlHandle handle
) {
    Sketch* ret = nullptr;

    if (handle != nullptr) {
        if (handle->Magic() == SketchMagic)
            ret = static_cast<SketchData*>(handle)->Pointer();
        else
            bu_log("CastSketch: wrong handle");
    }

    return ret;
}


Sketch::Segment* CastSketchSegment
(
    BrlHandle handle
) {
    Sketch::Segment* ret = nullptr;

    if (handle != nullptr) {
        const char* magic = handle->Magic();

        if (magic == SketchSegmentMagic)
            ret = static_cast<SketchSegmentData*>(handle)->Pointer();
        else if (magic == SketchLineMagic)
            ret = static_cast<SketchLineData*>(handle)->Pointer();
        else if (magic == SketchCircularArcMagic)
            ret = static_cast<SketchCircularArcData*>(handle)->Pointer();
        else if (magic == SketchNurbMagic)
            ret = static_cast<SketchNurbData*>(handle)->Pointer();
        else if (magic == SketchBezierMagic)
            ret = static_cast<SketchBezierData*>(handle)->Pointer();
        else
            bu_log("CastSketchSegment: wrong handle");
    }

    return ret;
}


Sketch::Line* CastSketchLine
(
    BrlHandle handle
) {
    Sketch::Line* ret = nullptr;

    if (handle != nullptr) {
        if (handle->Magic() == SketchLineMagic)
            ret = static_cast<SketchLineData*>(handle)->Pointer();
        else
            bu_log("CastSketchLine: wrong handle");
    }

    return ret;
}


Sketch::CircularArc* CastSketchCircularArc
(
    BrlHandle handle
) {
    Sketch::CircularArc* ret = nullptr;

    if (handle != nullptr) {
        if (handle->Magic() == SketchCircularArcMagic)
            ret = static_cast<SketchCircularArcData*>(handle)->Pointer();
        else
            bu_log("CastSketchCircularArc: wrong handle");
    }

    return ret;
}


Sketch::Nurb* CastSketchNurb
(
    BrlHandle handle
) {
    Sketch::Nurb* ret = nullptr;

    if (handle != nullptr) {
        if (handle->Magic() == SketchNurbMagic)
            ret = static_cast<SketchNurbData*>(handle)->Pointer();
        else
            bu_log("CastSketchNurb: wrong handle");
    }

    return ret;
}


Sketch::Bezier* CastSketchBezier
(
    BrlHandle handle
) {
    Sketch::Bezier* ret = nullptr;

    if (handle != nullptr) {
        if (handle->Magic() == SketchBezierMagic)
            ret = static_cast<SketchBezierData*>(handle)->Pointer();
        else
            bu_log("CastSketchBezier: wrong handle");
    }

    return ret;
}


Sphere* CastSphere
(
    BrlHandle handle
) {
    Sphere* ret = nullptr;

    if (handle != nullptr) {
        const char* handleMagic = handle->Magic();

        if (handleMagic == SphereMagic)
            ret = static_cast<SphereData*>(handle)->Pointer();
        else
            bu_log("CastSphere: wrong handle");
    }

    return ret;
}


Torus* CastTorus
(
    BrlHandle handle
) {
    Torus* ret = nullptr;

    if (handle != nullptr) {
        const char* handleMagic = handle->Magic();

        if (handleMagic == TorusMagic)
            ret = static_cast<TorusData*>(handle)->Pointer();
        else
            bu_log("CastTorus: wrong handle");
    }

    return ret;
}


Unknown* CastUnknown
(
    BrlHandle handle
) {
    Unknown* ret = nullptr;

    if (handle != nullptr) {
        if (handle->Magic() == UnknownMagic)
            ret = static_cast<UnknownData*>(handle)->Pointer();
        else
            bu_log("CastUnknown: wrong handle");
    }

    return ret;
}
