#ifndef _VIEWER_H_
#define _VIEWER_H_

#define M_PI 3.1415926535897932384626433832795

//#define GLUT_DISABLE_ATEXIT_HACK
#include <math.h>
#include<vector>
#include<string>
#include"../freeglut/glut.h"
#include"../freeglut/freeglut.h"
#include"Arcball.h"
#include"Point.h"
#include"quat.h"

#define STB_IMAGE_IMPLEMENTATION
#include"stb_image.h"


using namespace ViewerLib;

using namespace std;

/* window width and height */
int win_width, win_height;//record the current size of the window
int gButton;//record the current mouse button 
int startx, starty;//record the postion when the button was pushed down

/* rotation quaternion and translation vector for the object */
CQrot       ObjRot(0, 0, 1, 0);
CPoint      ObjTrans(0, 0, 0);

/* arcball object */
CArcball arcball;

/* ȫ�����������0 ��ʾδ���أ� */
unsigned int gTexture = 0;
vector<string> gTextureFiles;
int gTextureIndex = -1;

/*variable for control*/
/* ��Ĭ����ʾ��ΪԲ���壨7�� */
int show_mode = 6;

/* ---------- helper geometry draw routines ---------- */

/* ����һ������ɫ�������壬������ԭ�㣬�߳� = size
   �� gTexture != 0 ��������������ͬһ������ÿ����ʹ�� 0..1 �� UV�� */
void drawCube(float size)
{
	float h = size * 0.5f;

	// ��������������ò��󶨣�ʹ�� GL_MODULATE �ù�����������ͬ����
	if (gTexture) {
		glEnable(GL_TEXTURE_2D);
		glBindTexture(GL_TEXTURE_2D, gTexture);
		glTexEnvf(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);
		// �ð�ɫ��Ϊ����ɫ�Ա����޸�������ɫ��������Ȼ��Ч
		glColor3f(1.0f, 1.0f, 1.0f);
	}

	glBegin(GL_QUADS);
	// +Z �� (�������갴 (s,t) = (0,0) .. (1,1))
	glNormal3f(0, 0, 1);
	if (gTexture) glTexCoord2f(0.0f, 0.0f);
	glVertex3f(-h, -h, h);
	if (gTexture) glTexCoord2f(1.0f, 0.0f);
	glVertex3f(h, -h, h);
	if (gTexture) glTexCoord2f(1.0f, 1.0f);
	glVertex3f(h, h, h);
	if (gTexture) glTexCoord2f(0.0f, 1.0f);
	glVertex3f(-h, h, h);

	// -Z ��
	glNormal3f(0, 0, -1);
	if (gTexture) glTexCoord2f(0.0f, 0.0f);
	glVertex3f(-h, -h, -h);
	if (gTexture) glTexCoord2f(0.0f, 1.0f);
	glVertex3f(-h, h, -h);
	if (gTexture) glTexCoord2f(1.0f, 1.0f);
	glVertex3f(h, h, -h);
	if (gTexture) glTexCoord2f(1.0f, 0.0f);
	glVertex3f(h, -h, -h);

	// +Y ��
	glNormal3f(0, 1, 0);
	if (gTexture) glTexCoord2f(0.0f, 0.0f);
	glVertex3f(-h, h, -h);
	if (gTexture) glTexCoord2f(0.0f, 1.0f);
	glVertex3f(-h, h, h);
	if (gTexture) glTexCoord2f(1.0f, 1.0f);
	glVertex3f(h, h, h);
	if (gTexture) glTexCoord2f(1.0f, 0.0f);
	glVertex3f(h, h, -h);

	// -Y ��
	glNormal3f(0, -1, 0);
	if (gTexture) glTexCoord2f(0.0f, 0.0f);
	glVertex3f(-h, -h, -h);
	if (gTexture) glTexCoord2f(1.0f, 0.0f);
	glVertex3f(h, -h, -h);
	if (gTexture) glTexCoord2f(1.0f, 1.0f);
	glVertex3f(h, -h, h);
	if (gTexture) glTexCoord2f(0.0f, 1.0f);
	glVertex3f(-h, -h, h);

	// +X ��
	glNormal3f(1, 0, 0);
	if (gTexture) glTexCoord2f(0.0f, 0.0f);
	glVertex3f(h, -h, -h);
	if (gTexture) glTexCoord2f(0.0f, 1.0f);
	glVertex3f(h, h, -h);
	if (gTexture) glTexCoord2f(1.0f, 1.0f);
	glVertex3f(h, h, h);
	if (gTexture) glTexCoord2f(1.0f, 0.0f);
	glVertex3f(h, -h, h);

	// -X ��
	glNormal3f(-1, 0, 0);
	if (gTexture) glTexCoord2f(0.0f, 0.0f);
	glVertex3f(-h, -h, -h);
	if (gTexture) glTexCoord2f(1.0f, 0.0f);
	glVertex3f(-h, -h, h);
	if (gTexture) glTexCoord2f(1.0f, 1.0f);
	glVertex3f(-h, h, h);
	if (gTexture) glTexCoord2f(0.0f, 1.0f);
	glVertex3f(-h, h, -h);

	glEnd();

	if (gTexture) {
		glDisable(GL_TEXTURE_2D);
	}
}

/* ����Բ���壨���ǣ���Բ����ԭ�㣬�߶��� Z �� */
void drawCylinder(float radius, float height, int slices)
{
	const float half = height * 0.5f;
	const float twopi = 2.0f * (float)M_PI;

	// ���� (triangle strip)
	glBegin(GL_TRIANGLE_STRIP);
	for (int i = 0; i <= slices; ++i) {
		float theta = (float)i / slices * twopi;
		float x = cosf(theta);
		float y = sinf(theta);
		glNormal3f(x, y, 0.0f);
		glColor3f(0.8f, 0.4f, 0.1f);
		glVertex3f(radius * x, radius * y, half);
		glColor3f(0.6f, 0.6f, 0.2f);
		glVertex3f(radius * x, radius * y, -half);
	}
	glEnd();

	// �ϸ� (triangle fan)
	glBegin(GL_TRIANGLE_FAN);
	glNormal3f(0, 0, 1);
	glColor3f(0.7f, 0.7f, 0.7f);
	glVertex3f(0, 0, half); // center
	for (int i = 0; i <= slices; ++i) {
		float theta = (float)i / slices * twopi;
		float x = cosf(theta), y = sinf(theta);
		glVertex3f(radius * x, radius * y, half);
	}
	glEnd();

	// �¸� (triangle fan)
	glBegin(GL_TRIANGLE_FAN);
	glNormal3f(0, 0, -1);
	glColor3f(0.5f, 0.5f, 0.8f);
	glVertex3f(0, 0, -half); // center
	for (int i = 0; i <= slices; ++i) {
		float theta = (float)i / slices * -twopi;
		float x = cosf(theta), y = sinf(theta);
		glVertex3f(radius * x, radius * y, -half);
	}
	glEnd();
}

/*! setup the object, transform from the world to the object coordinate system */
void setupObject(void)
{
	double rot[16];

	glTranslated(ObjTrans[0], ObjTrans[1], ObjTrans[2]);
	ObjRot.convert(rot);

	glMultMatrixd((GLdouble*)rot);
}

/*! the eye is always fixed at world z = +5 */
void setupEye(void) {
	glLoadIdentity();//reset the trans matrix to indentity matrix
	gluLookAt(0, 0, 5, 0, 0, 0, 0, 1, 0);//we are facing the z direction and up direction is y axis
}

/*! draw mesh */
void draw_mesh()
{
	switch (show_mode)
	{
	case 0:
		glPointSize(10);
		glBegin(GL_POINTS);

		glVertex3f(1, 0, 0);

		glEnd();
		break;
	case 1:
		//draw line
		glLineWidth(5.0);
		glBegin(GL_LINES);


		glVertex3f(1, 0, 0);
		glColor3f(1, 0, 0);
		glVertex3f(0, 1, 0);
		glColor3f(0, 1, 0);

		glEnd();
		glLineWidth(5.0);
		break;
	case 2:

		//draw strip
		glLineWidth(5.0);
		glBegin(GL_LINE_STRIP);

		glColor3f(1, 0, 0);
		glVertex3f(1, 0, 0);

		glColor3f(0, 1, 0);
		glVertex3f(0, 1, 0);

		glColor3f(0, 0, 1);
		glVertex3f(0, 0, 1);

		glColor3f(1, 0, 0);
		glVertex3f(1, 0, 0);

		glEnd();
		glLineWidth(5.0);
		break;
	case 3:
		//draw Polygon
		glBegin(GL_POLYGON);

		glColor3f(1, 0, 0);
		glVertex3f(1, 0, 0);
		glNormal3d(1, 1, 1);

		glColor3f(0, 1, 0);
		glVertex3f(0, 1, 0);
		glNormal3d(1, 1, 1);

		glColor3f(0, 0, 1);
		glVertex3f(0, 0, 1);
		glNormal3d(1, 1, 1);

		glEnd();
		break;

	case 4:

		//draw Polygon
		glBegin(GL_POLYGON);

		glColor3f(1, 0, 0);
		glVertex3f(0, 0, 0);

		glColor3f(0, 1, 0);
		glVertex3f(1, 0, 0);

		glColor3f(0, 0, 1);
		glVertex3f(1, 1, 0);

		glColor3f(0, 0, 1);
		glVertex3f(0, 1, 0);

		glEnd();

		break;

	case 5:

		if (gTexture) {
			glTexEnvf(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_REPLACE);
			//glTexEnvf(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_BLEND);
			glEnable(GL_TEXTURE_2D);
			glBindTexture(GL_TEXTURE_2D, gTexture);
		}

		//draw Polygon
		glBegin(GL_POLYGON);

		glColor3f(1, 0, 0);
		if (gTexture) glTexCoord2d(0, 0);
		glVertex3f(0, 0, 0);

		glColor3f(0, 1, 0);
		if (gTexture) glTexCoord2d(1, 0);
		glVertex3f(1, 0, 0);

		glColor3f(0, 0, 1);
		if (gTexture) glTexCoord2d(1, 1);
		glVertex3f(1, 1, 0);

		glColor3f(0, 0, 1);
		if (gTexture) glTexCoord2d(0, 1);
		glVertex3f(0, 1, 0);

		glEnd();

		if (gTexture) {
			glDisable(GL_TEXTURE_2D);
		}

		break;

	case 6:
		// ������
		glPushMatrix();
		glScalef(1.5f, 1.5f, 1.5f); // �ʵ������Ա�۲�
		drawCube(1.0f);
		glPopMatrix();
		break;

	case 7:
		// Բ����
		glPushMatrix();
		drawCylinder(0.7f, 1.6f, 48);
		glPopMatrix();
		break;

	default:
		break;
	}
}

/*! display call back function*/
void display()
{
	/* clear frame buffer */
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	/* transform from the eye coordinate system to the world system */
	setupEye();
	glPushMatrix();
	/* transform from the world to the ojbect coordinate system */
	setupObject();
	/* draw the mesh */
	draw_mesh();

	glPopMatrix();
	glutSwapBuffers();
}

/*! Called when a "resize" event is received by the window. */
void reshape(int w, int h)
{
	float ar;

	win_width = w;
	win_height = h;

	ar = (float)(w) / h;
	glViewport(0, 0, w, h);               /* Set Viewport */
	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();

	// magic imageing commands
	gluPerspective(40.0, /* field of view in degrees */
		ar, /* aspect ratio */
		1.0, /* Z near */
		100.0 /* Z far */);

	glMatrixMode(GL_MODELVIEW);

	glutPostRedisplay();
}

bool initialize_texture(const char* imagefile);

/*! helper function to remind the user about commands, hot keys */
void help()
{
	cout << "Keyboard: a/d switch geometry example, t switch texture example, Esc exit" << endl;
}

/*! Keyboard call back function */
void keyBoard(unsigned char key, int x, int y)
{

	switch (key)
	{
	case 't':
		if (!gTextureFiles.empty()) {
			int next = (gTextureIndex + 1) % (int)gTextureFiles.size();
			if (initialize_texture(gTextureFiles[next].c_str())) {
				gTextureIndex = next;
				cout << "Current texture example: " << (gTextureIndex + 1)
					<< "/" << gTextureFiles.size()
					<< " -> " << gTextureFiles[gTextureIndex] << endl;
			}
		}
		break;
	case 'd':
		show_mode = (show_mode - 1 + 8) % 8; // ���ѭ��
		break;
	case 'q':

		break;
	case 'a':
		show_mode = (show_mode + 1) % 8; // ��ǰѭ����0..7��
		break;


	case 27:
		exit(0);
		break;
	}

	glutPostRedisplay();
}

/*! mouse click call back function */
void mouseClick(int button, int state, int x, int y) {


	/* set up an arcball around the Eye's center
	switch y coordinates to right handed system  */

	if (button == GLUT_LEFT_BUTTON && state == GLUT_DOWN)
	{
		gButton = GLUT_LEFT_BUTTON;
		arcball = CArcball(win_width, win_height, x - win_width / 2, win_height - y - win_height / 2);
	}

	if (button == GLUT_MIDDLE_BUTTON && state == GLUT_DOWN) {
		startx = x;
		starty = y;
		gButton = GLUT_MIDDLE_BUTTON;
	}

	if (button == GLUT_RIGHT_BUTTON && state == GLUT_DOWN) {
		startx = x;
		starty = y;
		gButton = GLUT_RIGHT_BUTTON;
	}
	return;
}

/*! mouse motion call back function */
void mouseMove(int x, int y)
{
	CPoint trans;
	CQrot       rot;

	/* rotation, call arcball */
	if (gButton == GLUT_LEFT_BUTTON)
	{
		rot = arcball.update(x - win_width / 2, win_height - y - win_height / 2);
		ObjRot = rot * ObjRot;
		glutPostRedisplay();
	}

	/*xy translation */
	if (gButton == GLUT_MIDDLE_BUTTON)
	{
		double scale = 10. / win_height;
		trans = CPoint(scale * (x - startx), scale * (starty - y), 0);
		startx = x;
		starty = y;
		ObjTrans = ObjTrans + trans;
		glutPostRedisplay();
	}

	/* zoom in and out */
	if (gButton == GLUT_RIGHT_BUTTON) {
		double scale = 10. / win_height;
		trans = CPoint(0, 0, scale * (starty - y));
		startx = x;
		starty = y;
		ObjTrans = ObjTrans + trans;
		glutPostRedisplay();
	}

}

/*! setup GL states */
void setupGLstate() {

	GLfloat lightOneColor[] = { 1, 1, 1, 1 };
	GLfloat lightOneColor1[] = { 1, 1, 1, 1 };
	GLfloat globalAmb[] = { .1, .1, .1, 1 };
	GLfloat lightOnePosition[] = { .0, .0, 1, 0.0 };
	GLfloat lightOnePosition1[] = { .0, .0, -1, 0.0 };

	glEnable(GL_CULL_FACE);
	glFrontFace(GL_CCW);
	glEnable(GL_DEPTH_TEST);
	glClearColor(0.5, 0.5, 0.5, 0);//set the background color
	glShadeModel(GL_SMOOTH);


	glEnable(GL_LIGHT1);
	glEnable(GL_LIGHT2);
	glEnable(GL_LIGHTING);
	glEnable(GL_NORMALIZE);
	glEnable(GL_COLOR_MATERIAL);

	glLightfv(GL_LIGHT1, GL_DIFFUSE, lightOneColor);
	glLightfv(GL_LIGHT2, GL_DIFFUSE, lightOneColor1);
	glLightModelfv(GL_LIGHT_MODEL_AMBIENT, globalAmb);

	glLightfv(GL_LIGHT1, GL_POSITION, lightOnePosition);
	glLightfv(GL_LIGHT2, GL_POSITION, lightOnePosition1);

	GLfloat diffuseMaterial[4] = { 0.5, 0.5, 0.5, 1.0 };
	GLfloat mat_specular[] = { 1.0, 1.0, 1.0, 1.0 };

	glEnable(GL_DEPTH_TEST);
	glMaterialfv(GL_FRONT, GL_DIFFUSE, diffuseMaterial);
	glMaterialfv(GL_FRONT, GL_SPECULAR, mat_specular);
	glMaterialf(GL_FRONT, GL_SHININESS, 25.0);
	glColorMaterial(GL_FRONT, GL_AMBIENT_AND_DIFFUSE);

}

/*! setup the texture*/
bool initialize_texture(const char* imagefile)
{
	if (gTexture) {
		glDeleteTextures(1, &gTexture);
		gTexture = 0;
	}

	if (imagefile == NULL || imagefile[0] == '\0') {
		return false;
	}

	int width, height, nrChannels;
	unsigned char* data = stbi_load(imagefile, &width, &height, &nrChannels, 0);
	if (!data)
	{
		cout << "Failed to load texture: " << imagefile
			<< " (" << stbi_failure_reason() << ")" << endl;
		return false;
	}

	GLenum format = 0;
	switch (nrChannels)
	{
	case 1:
		format = GL_LUMINANCE;
		break;
	case 2:
		format = GL_LUMINANCE_ALPHA;
		break;
	case 3:
		format = GL_RGB;
		break;
	case 4:
		format = GL_RGBA;
		break;
	default:
		cout << "Unsupported channel count: " << nrChannels
			<< " for texture " << imagefile << endl;
		stbi_image_free(data);
		return false;
	}

	// ʹ��ȫ���������
	glGenTextures(1, &gTexture);
	glBindTexture(GL_TEXTURE_2D, gTexture);
	glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
	// Ϊ��ǰ�󶨵������������û��ơ����˷�ʽ
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
	glTexImage2D(GL_TEXTURE_2D, 0, format, width, height, 0, format, GL_UNSIGNED_BYTE, data);
	if (nrChannels == 2 || nrChannels == 4)
	{
		glEnable(GL_BLEND);
		glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
	}
	cout << "Loaded texture: " << imagefile
		<< " (" << width << "x" << height
		<< ", channels=" << nrChannels << ")" << endl;
	stbi_image_free(data);
	return true;
}

/*! viewer*/
void viewer(int argc, char** argv)
{
	/* glut stuff */
	glutInit(&argc, argv);                /* Initialize GLUT */
	glutInitDisplayMode(GLUT_RGB | GLUT_DOUBLE | GLUT_DEPTH);
	glutInitWindowSize(800, 800);
	glutCreateWindow("Mesh Viewer");        /* Create window with given title */
	glViewport(0, 0, 800, 800);

	glutDisplayFunc(display);             /* Set-up callback functions */
	glutReshapeFunc(reshape);
	glutMouseFunc(mouseClick);
	glutMotionFunc(mouseMove);
	glutKeyboardFunc(keyBoard);
	setupGLstate();
	help();
	//when there is a image input
	if (argc >= 2)
	{
		for (int i = 1; i < argc; ++i)
		{
			gTextureFiles.push_back(argv[i]);
		}
		if (initialize_texture(gTextureFiles[0].c_str())) {
			gTextureIndex = 0;
		}
		cout << "Loaded " << gTextureFiles.size() << " texture example(s)." << endl;
	}

	glutMainLoop();                       /* Start GLUT event-processing loop */

}



#endif
