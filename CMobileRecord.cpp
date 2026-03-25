#include "stdafx.h"
#include "CMobileRecord.h"

CMobileRecord::CMobileRecord(QObject *parent)
	: QObject(parent)
{
	//test();
}

CMobileRecord::~CMobileRecord()
{}

void CMobileRecord::serializeData(const QString& filePath)
{
	QFile file(filePath);
	if (file.open(QIODevice::WriteOnly)) {
		QDataStream stream(&file);
		
		stream << (*this);
		file.close();
	}
	else {
		qDebug() << "Failed to open file for writing.";
	}
}

void CMobileRecord::deserializeData(const QString& filePath)
{
	QFile file(filePath);
	if (file.open(QIODevice::ReadOnly)) {
		QDataStream stream(&file);

		stream >> (*this);
		file.close();
	}
	else {
		qDebug() << "Failed to open file for reading.";
	}
}

QDataStream& operator<<(QDataStream& stream, const CMobileRecord& data)//序列化
{
	stream << data.name_;

	int part_num = data.parts_.size();
	stream << part_num;

	for (int i = 0; i < part_num; i++)
	{
		stream << data.parts_.at(i).part_name << data.parts_.at(i).part_file << data.parts_.at(i).part_color << data.parts_.at(i).if_move;
	}

	int frange_num = data.franges_.size();
	stream << frange_num;

	for (int i = 0; i < frange_num; i++)
	{
		stream << data.franges_.at(i).x_ << data.franges_.at(i).y_ << data.franges_.at(i).z_ << data.franges_.at(i).rx_ << data.franges_.at(i).ry_ << data.franges_.at(i).rz_;
	}
	
	stream << data.base_.x_ << data.base_.y_ << data.base_.z_ << data.base_.rx_ << data.base_.ry_ << data.base_.rz_;
	stream << data.dof_.x_  << data.dof_.y_  << data.dof_.z_  << data.dof_.rx_  << data.dof_.ry_  << data.dof_.rz_;

	return stream;
}

QDataStream& operator>>(QDataStream& stream, CMobileRecord& data)//反序列化
{
	stream >> data.name_;

	int part_num;
	stream >> part_num;

	data.parts_.clear();
	for (int i = 0; i < part_num; i++)
	{
		CMobilePart onePart;
		stream >> onePart.part_name >> onePart.part_file >> onePart.part_color >> onePart.if_move;
		data.parts_.push_back(onePart);
	}

	int frange_num;
	stream >> frange_num;

	data.franges_.clear();
	for (int i = 0; i < frange_num; i++)
	{
		CRobotParaEuler one_para;
		stream >> one_para.x_ >> one_para.y_ >> one_para.z_ >> one_para.rx_ >> one_para.ry_ >> one_para.rz_;
		data.franges_.push_back(one_para);
	}
	

	stream >> data.base_.x_ >> data.base_.y_ >> data.base_.z_ >> data.base_.rx_ >> data.base_.ry_ >> data.base_.rz_;
	stream >> data.dof_.x_  >> data.dof_.y_  >> data.dof_.z_  >> data.dof_.rx_  >> data.dof_.ry_  >> data.dof_.rz_;

	return stream;
}

void CMobileRecord::test()
{
	CMobilePart p1; p1.part_file = "Garage.STL"; p1.part_color.setRgb(255, 255, 255);
	parts_.push_back(p1);
	//
	CRobotParaEuler frange1;
	frange1.setValue(100, 200, 300, 0, 0, 0);
	franges_.push_back(frange1);
	//
	base_.setValue(0, 0, 0, 0, 0, 0);
	//
	dof_.setAllOk();
}

void CMobileRecord::setName(QString _name)
{
	name_ = _name;
}

void CMobileRecord::pushPart(QString _partfile, QColor _color)
{
	CMobilePart onePart;
	onePart.part_file = _partfile;
	onePart.part_color = _color;
	parts_.push_back(onePart);
}

void CMobileRecord::pushPart(CMobilePart _onePart)
{
	parts_.push_back(_onePart);
}

void CMobileRecord::pushFlange(CRobotParaEuler _oneFlange)
{
	franges_.push_back(_oneFlange);
}

void CMobileRecord::deletFlange(int _id)
{
	int num = franges_.size();

	std::vector<CRobotParaEuler>::iterator i;  //定义正向迭代器
	i = franges_.begin();
	i = i + _id;

	if (_id < num)
	{
		franges_.erase(i);
	}
}

void CMobileRecord::pushFlange(double _x, double _y, double _z, double _rx, double _ry, double _rz)
{
	CRobotParaEuler _oneFlange;
	_oneFlange.x_ = _x;
	_oneFlange.y_ = _y;
	_oneFlange.z_ = _z;
	_oneFlange.rx_ = _rx;
	_oneFlange.ry_ = _ry;
	_oneFlange.rz_ = _rz;
	franges_.push_back(_oneFlange);
}

void CMobileRecord::setFreedom(bool _x, bool _y, bool _z, bool _rx, bool _ry, bool _rz)
{
	dof_.x_ = _x;
	dof_.y_ = _y;
	dof_.z_ = _z;
	dof_.rx_ = _rx;
	dof_.ry_ = _ry;
	dof_.rz_ = _rz;
}

void CMobileRecord::setFreedom(int _id, bool ifCheck)
{
	switch (_id)
	{
	case 0:
		dof_.x_ = ifCheck;
		break;
	case 1:
		dof_.y_ = ifCheck;
		break;
	case 2:
		dof_.z_ = ifCheck;
		break;
	case 3:
		dof_.rx_ = ifCheck;
		break;
	case 4:
		dof_.ry_ = ifCheck;
		break;
	case 5:
		dof_.rz_ = ifCheck;
		break;
	default:
		break;
	}
}

freedom_def CMobileRecord::fetFreedom()
{
	return dof_;
}
