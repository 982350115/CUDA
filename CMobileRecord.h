#pragma once
#include "defines_qt.h"
#include <QObject>
#include "CMobilePart.h"
#include "CRobotParaEuler.h"

struct freedom_def
{
	bool x_  = true;
	bool y_  = true;
	bool z_  = true;
	bool rx_ = true;
	bool ry_ = true;
	bool rz_ = true;

	void setAllOk() {
		x_ = true; y_ = true; z_ = true; rx_ = true; ry_ = true; rz_ = true;
	}

	void setAllNo() {
		x_ = false; y_ = false; z_ = false; rx_ = false; ry_ = false; rz_ = false;
	}
};

class CMobileRecord  : public QObject
{
	Q_OBJECT

public:
	CMobileRecord(QObject *parent = nullptr);
	~CMobileRecord();

	void        serializeData(const QString& filePath);
	void        deserializeData(const QString& filePath);

	friend QDataStream& operator<<(QDataStream& stream, const CMobileRecord& data); // 序列化
	friend QDataStream& operator>>(QDataStream& stream, CMobileRecord& data); //反序列化

	void        test();

	void        setName(QString _name);
	void        pushPart(QString _partfile, QColor _color);
	void        pushPart(CMobilePart _onePart);
	void        pushFlange(CRobotParaEuler _oneFlange);
	void        pushFlange(double _x, double _y, double _z, double _rx, double _ry, double _rz);
	void        deletFlange(int _id);
	void        setFreedom(bool _x, bool _y, bool _z, bool _rx, bool _ry, bool _rz);
	void        setFreedom(int _id, bool ifCheck);
	freedom_def fetFreedom();
public:
	QString                          name_;
	QString                          picture_path_;
	CMobileParts                     parts_;
	std::vector<CRobotParaEuler>     franges_;
	CRobotParaEuler                  base_;
	freedom_def                      dof_;
};
