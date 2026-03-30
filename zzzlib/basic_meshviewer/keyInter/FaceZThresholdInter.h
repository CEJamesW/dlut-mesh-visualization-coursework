#ifndef _FACE_Z_THRESHOLD_INTER_H_
#define _FACE_Z_THRESHOLD_INTER_H_

#include<iostream>
using namespace std;

#include"viewerKeyInter.h"
#include"viewerParas.h"

namespace Viewer
{

	class CAdjustFaceZThresholdInter : public CKeyInter
	{
	public:
		CAdjustFaceZThresholdInter(unsigned char _key, CViewerParas* _pParas, double _delta)
			: CKeyInter(_key)
		{
			m_pParas = _pParas;
			m_delta = _delta;
		}
		~CAdjustFaceZThresholdInter() {};

		virtual void keyInter(int _x, int _y)
		{
			if (m_pParas == NULL)
				return;

			m_pParas->faceZThreshold += m_delta;
			m_pParas->contourZ = m_pParas->faceZThreshold;
			cout << "current contour level z0 = " << m_pParas->contourZ << endl;
		}

	protected:
		CViewerParas* m_pParas;
		double m_delta;
	};

}

#endif
