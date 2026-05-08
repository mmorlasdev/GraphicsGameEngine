#include "./Core/basic_sources.hpp"

std::map<std::string, std::shared_ptr<Assimp_Model>> Basic_Source::basic_meshes;
std::shared_ptr<Program> Basic_Source::base_shader;
std::shared_ptr<Program> Basic_Source::base_deferred;
Basic_Source::Basic_Source() {

	

}

std::shared_ptr<Assimp_Model> Basic_Source::get_cube() {
	return basic_meshes["cube"];
}
std::shared_ptr<Assimp_Model> Basic_Source::get_sphere() {
	return basic_meshes["sphere"];
}
void Basic_Source::InitBasicSources(){
	std::string cubeString = "../../assets/test_uvcube.fbx";
	auto cube_opt = Assimp_Model::make(cubeString);
	assert(cube_opt.has_value());
	auto& cube = cube_opt.value();
	auto shared_cube = std::make_shared<Assimp_Model>(std::move(cube));
	basic_meshes["cube"] = shared_cube;


	auto sphere_opt = Assimp_Model::make("../../assets/sphere.obj");
	assert(sphere_opt.has_value());
	auto& sphere = sphere_opt.value();
	auto shared_sphere = std::make_shared<Assimp_Model>(std::move(sphere));
	basic_meshes["sphere"] = shared_sphere;

	std::string path = "../../shaders/light/light.shader";
	std::optional<Program> base_shader_opt = Program::make(path);
	base_shader = std::make_shared<Program>(std::move(base_shader_opt.value()));
	path = "../../shaders/Deferred/calculate_deferred/calculate_deferred.shader";
	std::optional<Program>  base_shader_opt_defferred = Program::make(path);
	base_deferred = std::make_shared<Program>(std::move(base_shader_opt_defferred.value()));
}