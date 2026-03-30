#ifndef _IMPLICIT_CURVE_INTER_H_
#define _IMPLICIT_CURVE_INTER_H_

#include<iostream>
using namespace std;

#include"viewerKeyInter.h"
#include"../viewerParas.h"

namespace Viewer
{
	class CToggleContourInter : public CKeyInter
	{
	public:
		CToggleContourInter(unsigned char _key, CViewerParas* _pParas)
			: CKeyInter(_key)
		{
			m_pParas = _pParas;
		}
		~CToggleContourInter() {};

		virtual void keyInter(int _x, int _y)
		{
			if (m_pParas == NULL)
				return;

			m_pParas->showContour = !m_pParas->showContour;
			cout << "show contour z = z0 : " << (m_pParas->showContour ? "on" : "off") << endl;
		}

	protected:
		CViewerParas* m_pParas;
	};

	class CToggleImplicitCurveInter : public CKeyInter
	{
	public:
		CToggleImplicitCurveInter(unsigned char _key, CViewerParas* _pParas)
			: CKeyInter(_key)
		{
			m_pParas = _pParas;
		}
		~CToggleImplicitCurveInter() {};

		virtual void keyInter(int _x, int _y)
		{
			if (m_pParas == NULL)
				return;

			m_pParas->showImplicitCurve = !m_pParas->showImplicitCurve;
			cout << "show implicit-surface intersection : "
				<< (m_pParas->showImplicitCurve ? "on" : "off") << endl;
		}

	protected:
		CViewerParas* m_pParas;
	};

	class CSwitchImplicitSurfaceInter : public CKeyInter
	{
	public:
		CSwitchImplicitSurfaceInter(unsigned char _key, CViewerParas* _pParas, int _surfaceType)
			: CKeyInter(_key)
		{
			m_pParas = _pParas;
			m_surfaceType = _surfaceType;
		}
		~CSwitchImplicitSurfaceInter() {};

		virtual void keyInter(int _x, int _y)
		{
			if (m_pParas == NULL)
				return;

			m_pParas->implicitSurfaceType = m_surfaceType;
			cout << "current implicit surface : "
				<< implicitSurfaceName(m_pParas->implicitSurfaceType) << endl;
		}

	protected:
		CViewerParas* m_pParas;
		int m_surfaceType;
	};

	class CAdjustImplicitSurfaceShiftInter : public CKeyInter
	{
	public:
		CAdjustImplicitSurfaceShiftInter(unsigned char _key, CViewerParas* _pParas, double _delta)
			: CKeyInter(_key)
		{
			m_pParas = _pParas;
			m_delta = _delta;
		}
		~CAdjustImplicitSurfaceShiftInter() {};

		virtual void keyInter(int _x, int _y)
		{
			if (m_pParas == NULL)
				return;

			m_pParas->implicitSurfaceShiftZ += m_delta;
			cout << "implicit surface z-shift = " << m_pParas->implicitSurfaceShiftZ << endl;
		}

	protected:
		CViewerParas* m_pParas;
		double m_delta;
	};

	class CResetImplicitSurfaceShiftInter : public CKeyInter
	{
	public:
		CResetImplicitSurfaceShiftInter(unsigned char _key, CViewerParas* _pParas)
			: CKeyInter(_key)
		{
			m_pParas = _pParas;
		}
		~CResetImplicitSurfaceShiftInter() {};

		virtual void keyInter(int _x, int _y)
		{
			if (m_pParas == NULL)
				return;

			m_pParas->implicitSurfaceShiftZ = 0.0;
			cout << "implicit surface z-shift reset to 0" << endl;
		}

	protected:
		CViewerParas* m_pParas;
	};
}

#endif
