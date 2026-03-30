#ifndef _VIEWER_PREPARES_H_
#define _VIEWER_PREPARES_H_

#include<limits>

#include"../viewerParas.h"
using namespace Viewer;
#include"../ImpOperS.h"
using namespace AlgoFrame;
#include"../attrCompute/MeshNormal.h"
using namespace MeshLib;

namespace Viewer
{
	template<typename M>
	class CPreNormalize : public COper
	{
	public:
		CPreNormalize(typename M* _pMesh) : COper()
		{
			m_pMesh = _pMesh;
		}
		~CPreNormalize() {};
	public:
		virtual void impOper()
		{
			if (m_pMesh == NULL)
				return;

			double minCoord[3] =
			{
				numeric_limits<double>::max(),
				numeric_limits<double>::max(),
				numeric_limits<double>::max()
			};
			double maxCoord[3] =
			{
				numeric_limits<double>::lowest(),
				numeric_limits<double>::lowest(),
				numeric_limits<double>::lowest()
			};
			bool hasVertex = false;

			for (M::MeshVertexIterator mv(m_pMesh); !mv.end(); ++mv)
			{
				hasVertex = true;
				M::CVertex* pVertex = mv.value();
				CPoint p = pVertex->point();
				for (int i = 0; i < 3; ++i)
				{
					if (p[i] < minCoord[i]) minCoord[i] = p[i];
					if (p[i] > maxCoord[i]) maxCoord[i] = p[i];
				}
			}

			if (!hasVertex)
				return;

			CPoint center(
				(minCoord[0] + maxCoord[0]) * 0.5,
				(minCoord[1] + maxCoord[1]) * 0.5,
				(minCoord[2] + maxCoord[2]) * 0.5);

			double dx = maxCoord[0] - minCoord[0];
			double dy = maxCoord[1] - minCoord[1];
			double dz = maxCoord[2] - minCoord[2];
			double maxSpan = dx;
			if (dy > maxSpan) maxSpan = dy;
			if (dz > maxSpan) maxSpan = dz;

			if (maxSpan <= 0.0)
				return;

			double scale = 2.0 / maxSpan;
			for (M::MeshVertexIterator mv(m_pMesh); !mv.end(); ++mv)
			{
				M::CVertex* pVertex = mv.value();
				pVertex->point() = (pVertex->point() - center) * scale;
			}
		}
	protected:
		typename M* m_pMesh;
	};

	
	template<typename M>
	class CPreNormal : public COper
	{
	public:
		CPreNormal(typename M* _pMesh,CViewerParas* _pParas=NULL) :COper()
		{
			pNormal = new CMeshNormal<M>(_pMesh);
			m_pParas = _pParas;
		}
		~CPreNormal() {};
	public:
		virtual void impOper()
		{
			if (m_pParas != NULL && m_pParas->computeNormal == true)
			{
				pNormal->_face_normal();
				pNormal->_vertex_face_normal();
				m_pParas->computeNormal = false;
			}
			if (m_pParas == NULL)
			{
				pNormal->_face_normal();
				pNormal->_vertex_face_normal();
			}

		}
	protected:
		CMeshNormal<M>* pNormal;
		CViewerParas* m_pParas;
	};

		
}






#endif
