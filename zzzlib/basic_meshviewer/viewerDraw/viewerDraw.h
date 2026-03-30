#ifndef _VIEWER_DRAW_H_
#define _VIEWER_DRAW_H_

#include<cmath>
#include<utility>
#include<vector>
using namespace std;

#include"../freeglut/glut.h"
#include"../freeglut/freeglut.h"
#include"ImpOperS.h"
#include"viewerParas.h"
using namespace Viewer;
#include"ColorSet.h"
using namespace ViewerColor;

namespace Viewer
{
	template<typename M>
	class CDrawVertices : public COper
	{
	public:
		CDrawVertices(typename M* _pMesh,CViewerParas* _pParas=NULL) : COper()
		{
			m_pMesh = _pMesh;
			m_pParas = _pParas;
		};
		~CDrawVertices() {};
	public:
		virtual void impOper()
		{
			if (m_pParas != NULL && m_pParas->mShowVertex == false)
				return;

			glEnable(GL_LIGHTING);
			glPointSize(1.0);
			glBegin(GL_POINTS);
			for (M::MeshVertexIterator viter(m_pMesh); !viter.end(); ++viter)
			{
				M::CVertex* pV = *viter;
				CPoint p = pV->point();
				/* use per-vertex color when available */
				if (pV->string().find(color_flag) != -1)
				{
					CPoint color = pV->rgb();
					glColor3f(color[0], color[1], color[2]);
				}
				else
				{
					glColor3f(default_color[0], default_color[1], default_color[2]);
				}
				glVertex3d(p[0], p[1], p[2]);
			}
			glEnd();
		}
	protected:
		typename M* m_pMesh;
		CViewerParas* m_pParas;
	};

	template<typename M>
	class CDrawEdges : public COper
	{
	public:
		CDrawEdges(typename M* _pMesh,CViewerParas* _pParas=NULL) : COper()
		{
			m_pMesh = _pMesh;
			m_pParas = _pParas;
		};
		~CDrawEdges() {};
	public:
		virtual void impOper()
		{
			if (m_pParas != NULL && 
				m_pParas->mShowEdge == false
				)
				return;
			
			glDisable(GL_LIGHTING);
			glLineWidth(0.6f);
			glColor3f(0.0f / 255.0f, 0.0f / 255.0f, 128.0f / 255.0f);
			glBegin(GL_LINES);
			for (M::MeshEdgeIterator eiter(m_pMesh); !eiter.end(); ++eiter)
			{
				M::CEdge* pE = *eiter;				
				glVertex3f(pE->halfedge(0)->source()->point()[0], 
					pE->halfedge(0)->source()->point()[1],
					pE->halfedge(0)->source()->point()[2]);
				glVertex3f(pE->halfedge(0)->target()->point()[0], 
					pE->halfedge(0)->target()->point()[1], 
					pE->halfedge(0)->target()->point()[2]);
			}
			glEnd();
		}
	protected:
		typename M* m_pMesh;
		CViewerParas* m_pParas;
	};

	template<typename M>
	class CDrawFaces : public COper
	{
	public:
		CDrawFaces(typename M* _pMesh,CViewerParas* _pParas=NULL) : COper()
		{
			m_pMesh = _pMesh;
			m_pParas = _pParas;
		};
		~CDrawFaces() {};
	public:
		virtual void impOper()
		{
			if (m_pParas != NULL && m_pParas->mShowFace == false)
				return;

			glEnable(GL_POLYGON_OFFSET_FILL);
			glPolygonOffset(2.0f, 2.0f);
			glEnable(GL_LIGHTING);
			//glColor3f(135.0 / 255.0f, 206.0 / 255.0f, 250.0 / 255.0f); 
			glColor3f(229.0 / 255.0, 162.0 / 255.0, 141.0 / 255.0);
			for (M::MeshFaceIterator fiter(m_pMesh); !fiter.end(); ++fiter)
			{
				M::CFace* pF = *fiter;
				if (m_pParas != NULL && m_pParas->filterFaceByZThreshold)
				{
					bool keepFace = true;
					for (M::FaceVertexIterator fviter(pF); !fviter.end(); ++fviter)
					{
						if ((*fviter)->point()[2] <= m_pParas->faceZThreshold)
						{
							keepFace = false;
							break;
						}
					}
					if (!keepFace)
						continue;
				}

				glBegin(GL_POLYGON);
				glNormal3d(pF->normal()[0], pF->normal()[1], pF->normal()[2]);
				for (M::FaceVertexIterator fviter(pF); !fviter.end(); ++fviter)
				{
					//glNormal3d((*fviter)->normal()[0], (*fviter)->normal()[1], (*fviter)->normal()[2]);
					glVertex3d((*fviter)->point()[0], (*fviter)->point()[1], (*fviter)->point()[2]);
				}
				glEnd();
			}
		}
	protected:
		typename M* m_pMesh;
		CViewerParas* m_pParas;
	};

	template<typename M>
	class CDrawCurveBase : public COper
	{
	public:
		CDrawCurveBase(typename M* _pMesh, CViewerParas* _pParas) : COper()
		{
			m_pMesh = _pMesh;
			m_pParas = _pParas;
		}
		~CDrawCurveBase() {};
	public:
		virtual void impOper()
		{
			if (m_pMesh == NULL || m_pParas == NULL || enabled() == false)
				return;

			glDisable(GL_LIGHTING);
			setupStyle();
			for (typename M::MeshFaceIterator fiter(m_pMesh); !fiter.end(); ++fiter)
			{
				drawFaceCurve(*fiter);
			}
		}
	protected:
		virtual bool enabled() const = 0;
		virtual double sampleValue(const CPoint& p) const = 0;
		virtual void setupStyle() const = 0;

		bool isZero(double value) const
		{
			return fabs(value) <= m_pParas->implicitCurveEps;
		}

		void addUniquePoint(vector<CPoint>& points, const CPoint& p) const
		{
			for (size_t i = 0; i < points.size(); ++i)
			{
				if ((points[i] - p).norm() <= 1e-6)
					return;
			}
			points.push_back(p);
		}

		void emitSegment(const CPoint& p0, const CPoint& p1) const
		{
			if ((p0 - p1).norm() <= 1e-6)
				return;

			glBegin(GL_LINES);
			glVertex3d(p0[0], p0[1], p0[2]);
			glVertex3d(p1[0], p1[1], p1[2]);
			glEnd();
		}

		void drawFaceCurve(typename M::CFace* pF) const
		{
			vector<typename M::CVertex*> faceVertices;
			for (typename M::FaceVertexIterator fviter(pF); !fviter.end(); ++fviter)
			{
				faceVertices.push_back(*fviter);
			}
			if (faceVertices.size() < 2)
				return;

			vector<CPoint> contourPoints;
			vector<pair<CPoint, CPoint> > edgeSegments;

			for (size_t i = 0; i < faceVertices.size(); ++i)
			{
				CPoint p0 = faceVertices[i]->point();
				CPoint p1 = faceVertices[(i + 1) % faceVertices.size()]->point();
				double v0 = sampleValue(p0);
				double v1 = sampleValue(p1);

				if (isZero(v0) && isZero(v1))
				{
					edgeSegments.push_back(pair<CPoint, CPoint>(p0, p1));
					continue;
				}
				if (isZero(v0))
				{
					addUniquePoint(contourPoints, p0);
					continue;
				}
				if (isZero(v1))
				{
					addUniquePoint(contourPoints, p1);
					continue;
				}
				if ((v0 < 0.0 && v1 > 0.0) || (v0 > 0.0 && v1 < 0.0))
				{
					double t = v0 / (v0 - v1);
					addUniquePoint(contourPoints, p0 + (p1 - p0) * t);
				}
			}

			for (size_t i = 0; i < edgeSegments.size(); ++i)
			{
				emitSegment(edgeSegments[i].first, edgeSegments[i].second);
			}

			if (edgeSegments.empty() && contourPoints.size() == 2)
			{
				emitSegment(contourPoints[0], contourPoints[1]);
			}
			else if (edgeSegments.empty() && contourPoints.size() > 2)
			{
				for (size_t i = 1; i < contourPoints.size(); ++i)
				{
					emitSegment(contourPoints[i - 1], contourPoints[i]);
				}
			}
		}
	protected:
		typename M* m_pMesh;
		CViewerParas* m_pParas;
	};

	template<typename M>
	class CDrawContour : public CDrawCurveBase<M>
	{
	public:
		CDrawContour(typename M* _pMesh, CViewerParas* _pParas)
			: CDrawCurveBase<M>(_pMesh, _pParas)
		{
		}
		~CDrawContour() {};
	protected:
		virtual bool enabled() const
		{
			return this->m_pParas->showContour;
		}

		virtual double sampleValue(const CPoint& p) const
		{
			return p[2] - this->m_pParas->contourZ;
		}

		virtual void setupStyle() const
		{
			glLineWidth(3.0f);
			glColor3f(220.0f / 255.0f, 74.0f / 255.0f, 74.0f / 255.0f);
		}
	};

	template<typename M>
	class CDrawImplicitIntersection : public CDrawCurveBase<M>
	{
	public:
		CDrawImplicitIntersection(typename M* _pMesh, CViewerParas* _pParas)
			: CDrawCurveBase<M>(_pMesh, _pParas)
		{
		}
		~CDrawImplicitIntersection() {};
	protected:
		virtual bool enabled() const
		{
			return this->m_pParas->showImplicitCurve;
		}

		virtual double sampleValue(const CPoint& p) const
		{
			double x = p[0];
			double y = p[1];
			double z = p[2] - this->m_pParas->implicitSurfaceShiftZ;

			if (this->m_pParas->implicitSurfaceType == ImplicitEllipsoid)
			{
				return x * x + y * y + z * z - this->m_pParas->implicitSphereRadiusSquared;
			}
			return x * x + y * y - z;
		}

		virtual void setupStyle() const
		{
			glLineWidth(2.5f);
			if (this->m_pParas->implicitSurfaceType == ImplicitEllipsoid)
			{
				glColor3f(55.0f / 255.0f, 132.0f / 255.0f, 220.0f / 255.0f);
				return;
			}
			glColor3f(36.0f / 255.0f, 170.0f / 255.0f, 77.0f / 255.0f);
		}
	};

}






#endif
