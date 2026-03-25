#pragma once


enum robot_brand
{
	robot_brand_generic = 0,
	robot_brand_kuka = 1,
	robot_brand_fanuc = 2,
	robot_brand_abb = 3,
	robot_brand_staubli = 4,
	robot_brand_motoman = 5,
	robot_brand_ur = 6,
	robot_brand_xyz = 7,
	robot_brand_robodk_python = 8,
	robot_brand_siasun = 9,
};

enum path_axis
{
	path_axis_none = -1,
	path_axis_x = 0,
	path_axis_y = 1,
	path_axis_z = 2,
	path_axis_barycenter = 3
};

enum  path_plane
{
	path_plane_xoy = 0,
	path_plane_yoz = 1,
	path_plane_zox = 2
};


enum offset_direction
{
	left_offset_direction = 1,
	right_offset_direction = -1
};

enum path_type
{
	path_type_machining = 0,
	path_type_rapid = 1,
	path_type_skim = 2,
	path_type_plunge = 3
};

enum tool_path_segment_type
{
	tool_path_segment_machining = 0,
	tool_path_segment_lead_in = 1,
	tool_path_segment_lead_out = 2,
	tool_path_segment_rapid = 3,
	tool_path_segment_link = 4,
};

enum  subject_event
{
	event_interactor = 1,
	tool_path_generator = 2
};

enum  select_mode
{
	select_mode_none = -1,
	select_mode_face = 0,
	select_mode_edge = 1,
	select_mode_point = 2,
	select_mode_blisk_face = 3,
	select_mode_blisk_interfere_face = 4,
	select_mode_blisk_leading_edge = 5,
	select_mode_blisk_tip_edge = 6,
	select_mode_blisk_trailing_edge = 7,
	select_mode_boundary_edge0 = 8,
	select_mode_boundary_edge1 = 9,
	select_mode_registration_source = 10,
	select_mode_registration_target = 11,
	select_mode_collision_face = 12,
};

enum  machine_type
{
	wrong   = 0,
	table   = 1,
	spindle = 2,
	hybrid  = 3,
};

enum  machine_mode
{
	node_wrong = 0,
	tableA_tableB = 1,
	tableA_tableC = 2,
	tableB_tableA = 3,
	tableB_tableC = 4,
	spindleA_spindleB = 5,
	spindleA_tableB = 6,
	spindleA_tableC = 7,
	spindleB_spindleA = 8,
	spindleB_tableA = 9,
	spindleB_tableC = 10,
	spindleC_spindleA = 11,
	spindleC_spindleB = 12,
};

const int cutter_end_milling_flat = 0;
const int cutter_end_milling_ball = 1;
const int cutter_drill = 2;
const int cutter_chamfer = 3;
const int cutter_round_nose = 4;
const int cutter_T_shape = 5;

//enum  tool_shape
//{
//	cutter_end_milling_flat = 0,
//	cutter_end_milling_ball = 1,
//	cutter_drill			= 2,
//	cutter_chamfer			= 3,
//	cutter_round_nose		= 4
//};




