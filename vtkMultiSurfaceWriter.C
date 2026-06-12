/*---------------------------------------------------------------------------*\
  OpenFOAM surface writer: vtkMulti
  Writes all sampled fields of one surface/time into one legacy VTK file.
\*---------------------------------------------------------------------------*/

#include "vtkMultiSurfaceWriter.H"
#include "OSspecific.H"
#include "makeSurfaceWriterMethods.H"
#include <fstream>
#include <string>

namespace Foam
{

makeSurfaceWriterType(vtkMultiSurfaceWriter);

void vtkMultiSurfaceWriter::writeGeometry
(
    std::ostream& os,
    const pointField& points,
    const faceList& faces
)
{
    os  << "# vtk DataFile Version 2.0\n"
        << "sampleSurface\n"
        << "ASCII\n"
        << "DATASET POLYDATA\n";

    os << "POINTS " << points.size() << " double\n";
    forAll(points, pointi)
    {
        const point& pt = points[pointi];
        os << scalar(pt.x()) << ' ' << scalar(pt.y()) << ' ' << scalar(pt.z()) << '\n';
    }
    os << '\n';

    label nNodes = 0;
    forAll(faces, facei)
    {
        nNodes += faces[facei].size();
    }

    os << "POLYGONS " << faces.size() << ' ' << faces.size() + nNodes << '\n';
    forAll(faces, facei)
    {
        const face& f = faces[facei];
        os << f.size();
        forAll(f, fp)
        {
            os << ' ' << f[fp];
        }
        os << '\n';
    }
}


bool vtkMultiSurfaceWriter::fileContains
(
    const fileName& fName,
    const std::string& text
)
{
    std::ifstream is(fName.c_str());
    std::string line;

    while (std::getline(is, line))
    {
        if (line.find(text) != std::string::npos)
        {
            return true;
        }
    }

    return false;
}


void vtkMultiSurfaceWriter::ensureDataHeader
(
    const fileName& outputFile,
    const label nValues,
    const bool isNodeValues
)
{
    const std::string header = isNodeValues ? "POINT_DATA" : "CELL_DATA";

    if (!fileContains(outputFile, header))
    {
        std::ofstream os(outputFile.c_str(), std::ios_base::app);
        os << '\n' << header << ' ' << nValues << '\n';
    }
}


template<class Type>
void vtkMultiSurfaceWriter::writeData
(
    std::ostream& os,
    const word& fieldName,
    const Field<Type>& values
)
{
    os << "SCALARS " << fieldName << " double 1\n";
    os << "LOOKUP_TABLE default\n";

    forAll(values, elemI)
    {
        os << scalar(0) << '\n';
    }
}


template<>
void vtkMultiSurfaceWriter::writeData<scalar>
(
    std::ostream& os,
    const word& fieldName,
    const Field<scalar>& values
)
{
    os << "SCALARS " << fieldName << " double 1\n";
    os << "LOOKUP_TABLE default\n";

    forAll(values, elemI)
    {
        if (elemI)
        {
            if (elemI % 10)
            {
                os << ' ';
            }
            else
            {
                os << '\n';
            }
        }
        os << scalar(values[elemI]);
    }
    os << '\n';
}


template<>
void vtkMultiSurfaceWriter::writeData<vector>
(
    std::ostream& os,
    const word& fieldName,
    const Field<vector>& values
)
{
    os << "VECTORS " << fieldName << " double\n";

    forAll(values, elemI)
    {
        const vector& v = values[elemI];
        os << scalar(v[0]) << ' ' << scalar(v[1]) << ' ' << scalar(v[2]) << '\n';
    }
}


template<>
void vtkMultiSurfaceWriter::writeData<sphericalTensor>
(
    std::ostream& os,
    const word& fieldName,
    const Field<sphericalTensor>& values
)
{
    os << "TENSORS " << fieldName << " double\n";

    forAll(values, elemI)
    {
        const scalar s = values[elemI][0];
        os << s << ' ' << 0 << ' ' << 0 << '\n'
           << 0 << ' ' << s << ' ' << 0 << '\n'
           << 0 << ' ' << 0 << ' ' << s << '\n';
    }
}


template<>
void vtkMultiSurfaceWriter::writeData<symmTensor>
(
    std::ostream& os,
    const word& fieldName,
    const Field<symmTensor>& values
)
{
    os << "TENSORS " << fieldName << " double\n";

    forAll(values, elemI)
    {
        const symmTensor& v = values[elemI];
        os << scalar(v.xx()) << ' ' << scalar(v.xy()) << ' ' << scalar(v.xz()) << '\n'
           << scalar(v.xy()) << ' ' << scalar(v.yy()) << ' ' << scalar(v.yz()) << '\n'
           << scalar(v.xz()) << ' ' << scalar(v.yz()) << ' ' << scalar(v.zz()) << '\n';
    }
}


template<>
void vtkMultiSurfaceWriter::writeData<tensor>
(
    std::ostream& os,
    const word& fieldName,
    const Field<tensor>& values
)
{
    os << "TENSORS " << fieldName << " double\n";

    forAll(values, elemI)
    {
        const tensor& v = values[elemI];
        os << scalar(v.xx()) << ' ' << scalar(v.xy()) << ' ' << scalar(v.xz()) << '\n'
           << scalar(v.yx()) << ' ' << scalar(v.yy()) << ' ' << scalar(v.yz()) << '\n'
           << scalar(v.zx()) << ' ' << scalar(v.zy()) << ' ' << scalar(v.zz()) << '\n';
    }
}


template<class Type>
void vtkMultiSurfaceWriter::writeTemplate
(
    const fileName& outputDir,
    const fileName& surfaceName,
    const pointField& points,
    const faceList& faces,
    const word& fieldName,
    const Field<Type>& values,
    const bool isNodeValues,
    const bool verbose
) const
{
    if (!isDir(outputDir))
    {
        mkDir(outputDir);
    }

    const fileName outputFile(outputDir/(surfaceName + ".vtk"));

    if (!isFile(outputFile))
    {
        std::ofstream os(outputFile.c_str());
        writeGeometry(os, points, faces);
    }

    ensureDataHeader(outputFile, values.size(), isNodeValues);

    std::ofstream os(outputFile.c_str(), std::ios_base::app);

    if (verbose)
    {
        Info<< "Appending field " << fieldName << " to " << outputFile << endl;
    }

    writeData(os, fieldName, values);
    os << '\n';
}


vtkMultiSurfaceWriter::vtkMultiSurfaceWriter()
:
    surfaceWriter()
{}


vtkMultiSurfaceWriter::~vtkMultiSurfaceWriter()
{}


void vtkMultiSurfaceWriter::write
(
    const fileName& outputDir,
    const fileName& surfaceName,
    const pointField& points,
    const faceList& faces,
    const bool verbose
) const
{
    if (!isDir(outputDir))
    {
        mkDir(outputDir);
    }

    const fileName outputFile(outputDir/(surfaceName + ".vtk"));
    std::ofstream os(outputFile.c_str());

    if (verbose)
    {
        Info<< "Writing geometry to " << outputFile << endl;
    }

    writeGeometry(os, points, faces);
}


defineSurfaceWriterWriteFields(vtkMultiSurfaceWriter);

} // End namespace Foam

// ************************************************************************* //
