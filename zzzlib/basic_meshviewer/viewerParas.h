#ifndef _ViewerParas_H_
#define _ViewerParas_H_

namespace Viewer
{
	enum EImplicitSurfaceType
	{
		ImplicitParaboloid = 0,
		ImplicitEllipsoid = 1
	};

	inline const char* implicitSurfaceName(int surfaceType)
	{
		if (surfaceType == ImplicitEllipsoid)
		{
			return "x^2 + y^2 + z^2 = 0.7";
		}
		return "x^2 + y^2 - z = 0";
	}

	class CViewerParas
	{
	public:
		CViewerParas()
		{
			mShow = true;
			mShowVertex = false;
			mShowEdge = false;
			mShowFace = true;
			useFaceNormal = false;

			computeNormal = true;
			filterFaceByZThreshold = false;
			faceZThreshold = 0.1;
			faceZThresholdStep = 0.05;
			showContour = true;
			contourZ = faceZThreshold;
			contourZStep = faceZThresholdStep;
			showImplicitCurve = true;
			implicitSurfaceType = ImplicitParaboloid;
			implicitSurfaceShiftZ = 0.0;
			implicitSurfaceShiftStep = 0.05;
			implicitSphereRadiusSquared = 0.7;
			implicitCurveEps = 1e-8;
		};
		~CViewerParas() {};
	public:/* basic display controls */
		bool mShow;
		bool mShowVertex;
		bool mShowEdge;
		bool mShowFace;
		bool useFaceNormal;
		/* preprocess flags and related runtime parameters */
		bool computeNormal;
		bool filterFaceByZThreshold;
		double faceZThreshold;
		double faceZThresholdStep;
		/* contour of z = z0 */
		bool showContour;
		double contourZ;
		double contourZStep;
		/* intersection curves with implicit surfaces */
		bool showImplicitCurve;
		int implicitSurfaceType;
		double implicitSurfaceShiftZ;
		double implicitSurfaceShiftStep;
		double implicitSphereRadiusSquared;
		double implicitCurveEps;
	};
}




#endif
