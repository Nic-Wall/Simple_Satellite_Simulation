//LEFT OFF ON TUTORIAL 2: WHAT ARE SHADERS AROUND THE TIME THE TRIANGLE MESH IS LOADED

//https://www.youtube.com/watch?v=4m9RHfdUU_M
//https://www.opengl-tutorial.org/

//Includes
#include "config.h"

//https://docs.python.org/2/extending/extending.html

//Forward declarations of functions
void python_debug(solarsystem solsys, double snapT, double endT);
unsigned int make_shader(const std::string& vertex_filepath, const std::string& fragment_filepath);
unsigned int make_module(const std::string& filepath, unsigned int module_type);

//Main
int main() {
    double AU= 1.496 * pow(10,11); //Meters in an AU
    //body var(name, mass (kg), radius(m), starting_position{x,y,z}, directional_velocity{x,y,z}, color(unsigned int))
    body sun(std::string ("Sun"), double (1.9891*pow(10,30)), double(696265000), coordinate {0,0,0}, coordinate {0,0,0}, int (0xdfe312));
    body earth(std::string ("Earth"), double (5.972*pow(10,24)), double(6378137), coordinate {AU, 0, 0}, coordinate {0,sqrt(G * sun.mass / AU),0}, int (0x2c3ddb));

    solarsystem milkyway(std::string ("MilkyWay"));
    milkyway.add_body(&sun); milkyway.add_body(&earth);
    //double snapshot= 86400 * 7;         //One week
    //double end_time= 86400 * 7 * 52;    //One year
    //milkyway.delta_time = 86400;  //update every 1 day
    double snapshot= 1;
    double end_time= 2;
    milkyway.delta_time= 1;
    python_debug(milkyway, snapshot, end_time);

    /*
    //Initialise GLFW
    if(!glfwInit()) {
        std::cout << "GLFW couldn't open";
        return -1;
    }

    //Settings for the window
    glfwWindowHint(GLFW_SAMPLES, 4);    //4x antialiasing
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);  //OpenGL version specification here...
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);  //... and here
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);    //Shouldn't be needed but included for MacOS
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);  //Don't use the old OpenGL

    //Create window and set it as the current context
    GLFWwindow* window;
    window = glfwCreateWindow(800, 800, "First Window", NULL, NULL);
    if(window == NULL) {    //Error handling in the event the window can't be opened (for whatever reason)
        std::cerr << "Failed to open GLFW window";
        glfwTerminate();
        return -1;
    }

    //Setting the window to current view
    glfwMakeContextCurrent(window);
    // Initialize GLAD
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        std::cerr << "Failed to initialize GLAD" << std::endl;
        return -1;
    }
    
    //Capture keys
    glfwSetInputMode(window, GLFW_STICKY_KEYS, GL_TRUE);

    //Create shader
    unsigned int shader = make_shader("../common/shaders/vertexsh.txt", "../common/shaders/fragmentsh.txt");

    //Background color
    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);   //Red, Green, Blue, Alpha

    while(!glfwWindowShouldClose(window)) {    //Closes when window is asked to close (X button on window)
        glfwPollEvents();

        glClear(GL_COLOR_BUFFER_BIT);
        glUseProgram(shader);
        glfwSwapBuffers(window);
    }

    //Delete shaders
    glDeleteProgram(shader);
    //Close GLFW
    glfwTerminate();
    */
    return 0;
}

void python_debug(solarsystem solsys, double snapT, double endT) {
    std::vector<body*> solsys_copy = solsys.get_bodies();  //Acquiring a copy of the bodies to make a map of
    std::map<std::string, std::vector<std::string>> bName_coords;   //Initializing the map used to store the bodies and their coordinates
    for(const auto b : solsys_copy) {
        bName_coords[b->name];  //Adding the bodies to the map
    }
    while(solsys.get_current_time() <= endT) {              //Until solsys current_time is equal to endT keep itterating
        solsys.calc_bodies_positions();                     //Calculate bodies positions
        if(fmod(solsys.get_current_time(), snapT) == 0) {   //If the snapshot time has been reached...
            solsys_copy = solsys.get_bodies();     //Acquire new copy of bodies with updated positions
            for(const auto b : solsys_copy) {      //Itterate through each body
                //Add a string of the coordinates to the map based on the body's name
                bName_coords[b->name].push_back(std::to_string(b->position.x) + "," + std::to_string(b->position.y) + "," + std::to_string(b->position.z) + " \n");
            }
        }
        solsys.move_time();
    }

    //Declaring temp file used to store coordinates without writing to disk constantly
    std::FILE* tempCoords= std::tmpfile();
    std::cout << "tempCoords successfully generated" << std::endl;
    //Printing coordinates and planet names and planet colors to temp file
    for(const auto b: solsys_copy) {
        std::fputs((b->name + std::string("\n")).c_str(), tempCoords);   //Printing the planet name as a C string
        for(const auto cs: bName_coords[b->name]) {                   //Itterating through all recorded coordinates of the one body
            std::fputs((cs + std::string("\n")).c_str(), tempCoords);     //Appending the coordinates to the temp file
        }
        std::fputs((std::string("END\n")).c_str(), tempCoords);          //Indicating the end of the coords has been reached (for the Python script's sake)
    }

    //Generating a plot using python's matplotlib
    /* WORKS ON ITS OWN
    //Setting PyStatus for error handling
    PyStatus status;
    //https://docs.python.org/3/c-api/init_config.html#c.PyConfig.home
    PyConfig config;
    PyConfig_InitPythonConfig(&config);
    config._init_main= 0;
    wchar_t python_home[] = L"./Object_Plotter/bin/python3.13";
    //wchar_t python_home[] = L"./Object_Plotter/lib/python3.13"; //Home: https://docs.python.org/3/using/cmdline.html#envvar-PYTHONHOME
    config.home = python_home;
    wchar_t python_path[] = L"./Object_Plotter/lib/python3.13/site-packages/";    //Modules: https://docs.python.org/3/c-api/init_config.html#c.PyConfig.pythonpath_env
    config.pythonpath_env = python_path;
    wchar_t platlib[] = L"./Object_Plotter/lib/";   //PlatLibDir: https://docs.python.org/3/using/cmdline.html#envvar-PYTHONPLATLIBDIR
    config.platlibdir = platlib;
    status= Py_InitializeFromConfig(&config);
    //Running the script
    FILE* file= fopen("./object_plotter.py", "r");
    PyRun_SimpleFile(file, "object_plotter.py");
    //Closing the initializer
    Py_FinalizeEx();      //Close the python interpreter
    */
    
    //HERE: https://stackoverflow.com/questions/77881387/how-to-embed-python-3-8-in-a-c-application-while-using-a-virtual-environment

    PyConfig config;


    //Removing temp file
    if(fclose(tempCoords) != 0) {
        std::cout << "Problem deleting tempCoords file" << std::endl;
    }
    else {
        std::cout << "tempCoords file successfully deleted" << std::endl;
    }
}

unsigned int make_shader(const std::string& vertex_filepath, const std::string& fragment_filepath) {
    //Make the modules (vertex and fragment)
    std::vector<unsigned int> modules;
    modules.push_back(make_module(vertex_filepath, GL_VERTEX_SHADER));
    modules.push_back(make_module(fragment_filepath, GL_FRAGMENT_SHADER));

    //Attach the shaders
    unsigned int shader= glCreateProgram();
    for(unsigned int shaderModule : modules) {
        glAttachShader(shader, shaderModule);
    }
    glLinkProgram(shader);

    //Make sure linking was a success
    int success;
    glGetProgramiv(shader, GL_LINK_STATUS, &success);
    if(!success) {
        char errorLog[1024];
        glGetProgramInfoLog(shader, 1024, NULL, errorLog);
        std::cerr << "Shader Linking error:\n" << errorLog << std::endl;
    }

    //No longer needed, so deleted
    for(unsigned int shaderModule : modules) {
        glDeleteShader(shaderModule);
    }
    return shader;
}

unsigned int make_module(const std::string& filepath, unsigned int module_type) {
    std::ifstream file;
    std::stringstream bufferedLines;
    std::string line;

    //Read in the shader files to a single string
    file.open(filepath);
    while(std::getline(file, line)) {
        bufferedLines << line << "\n";
    }
    std::string shaderSource = bufferedLines.str(); //Read lines from file
    const char* shaderSrc = shaderSource.c_str();   //Transform C++ string into C char* string
    bufferedLines.str("");  //Erase string stream
    file.close();   //Close file

    //Compile shader module
    unsigned int shaderModule = glCreateShader(module_type);
    glShaderSource(shaderModule, 1, &shaderSrc, NULL);  //Null specification searches whole file
    glCompileShader(shaderModule);
    //Make sure compilation was successful
    int success;
    glGetShaderiv(shaderModule, GL_COMPILE_STATUS, &success);
    if(!success) {
        char errorLog[1024];
        glGetShaderInfoLog(shaderModule, 1024, NULL, errorLog);
        std::cerr << "Shader module compilation error:\n" << errorLog << std::endl;
    }
    //Return the module
    return shaderModule;
}
