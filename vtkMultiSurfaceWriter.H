/*---------------------------------------------------------------------------*\
  OpenFOAM surface writer: vtkMulti
  Writes all sampled fields of one surface/time into one legacy VTK file.
\*---------------------------------------------------------------------------*/

#ifndef vtkMultiSurfaceWriter_H
#define vtkMultiSurfaceWriter_H

#include "surfaceWriter.H"
#include <ostream>

namespace Foam
{

class vtkMultiSurfaceWriter : public surfaceWriter
{
    static void writeGeometry
    (
        std::ostream& os,
        const pointField& points,
        const faceList& faces
    );

    static bool fileContains(const fileName& fName, const std::string& text);

    static void ensureDataHeader
    (
        const fileName& outputFile,
        const label nValues,
        const bool isNodeValues
    );

    template<class Type>
    static void writeData
    (
        std::ostream& os,
        const word& fieldName,
        const Field<Type>& values
    );

    template<class Type>
    void writeTemplate
    (
        const fileName& outputDir,
        const fileName& surfaceName,
        const pointField& points,
        const faceList& faces,
        const word& fieldName,
        const Field<Type>& values,
        const bool isNodeValues,
        const bool verbose
    ) const;

public:

    TypeName("vtkMulti");

    vtkMultiSurfaceWriter();

    virtual ~vtkMultiSurfaceWriter();

    virtual void write
    (
        const fileName& outputDir,
        const fileName& surfaceName,
        const pointField& points,
        const faceList& faces,
        const bool verbose = false
    ) const;

    virtual void write
    (
        const fileName& outputDir,
        const fileName& surfaceName,
        const pointField& points,
        const faceList& faces,
        const word& fieldName,
        const Field<scalar>& values,
        const bool isNodeValues,
        const bool verbose = false
    ) const;

    virtual void write
    (
        const fileName& outputDir,
        const fileName& surfaceName,
        const pointField& points,
        const faceList& faces,
        const word& fieldName,
        const Field<vector>& values,
        const bool isNodeValues,
        const bool verbose = false
    ) const;

    virtual void write
    (
        const fileName& outputDir,
        const fileName& surfaceName,
        const pointField& points,
        const faceList& faces,
        const word& fieldName,
        const Field<sphericalTensor>& values,
        const bool isNodeValues,
        const bool verbose = false
    ) const;

    virtual void write
    (
        const fileName& outputDir,
        const fileName& surfaceName,
        const pointField& points,
        const faceList& faces,
        const word& fieldName,
        const Field<symmTensor>& values,
        const bool isNodeValues,
        const bool verbose = false
    ) const;

    virtual void write
    (
        const fileName& outputDir,
        const fileName& surfaceName,
        const pointField& points,
        const faceList& faces,
        const word& fieldName,
        const Field<tensor>& values,
        const bool isNodeValues,
        const bool verbose = false
    ) const;
};

}

#endif

// ************************************************************************* //
