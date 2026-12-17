#include <iostream>
#include <string>
#include <vector>

#include "image.hpp"
#include "ast.hpp"
#include "lexer.hpp"
#include "parser.hpp"
#include "compiler.hpp"
#include "vm.hpp"
#include "benchmark.hpp"
#include "window.hpp"

enum class RunMode {
    Animate,
    StaticPPM,
    Benchmark
};

BytecodeProgram build_shader(const std::string& src){
    ExprPtr ast = Parser(tokenize(src)).parse();
    ast = fold_constants(std::move(ast));
    return compile(ast);
}

struct ShaderProgramSet{
    std::string name;
    BytecodeProgram r;
    BytecodeProgram g;
    BytecodeProgram b;
};

ShaderProgramSet compile_shader_set(const std::string& name, const std::string& sr, const std::string& sg, const std::string& sb){
    return ShaderProgramSet{
        name,
        build_shader(sr),
        build_shader(sg),
        build_shader(sb),
    };
}


int main(int argc, char* argv[]){
    try{
        RunMode mode = RunMode::Animate;

        std::string s1 = "0.5 + 0.5 * sin((x - 0.5) * (2.0 * 3.14159 * 6.0) + cos((y - 0.5) * (3.0 ^ 2 + 4.0 ^ 2) + t * 2.5))";
        std::string s2 = "0.5 + 0.5 * cos(sqrt((x - 0.5)^2 + (y - 0.5)^2) * (10.0 * 4.0) - t * 5.0)";
        std::string s3 = "0.5 + 0.5 * sin((x + y) * (5.0 * 4.0) + t * 3.0)";

        for(int i=1; i<argc; i++){
            std::string arg = argv[i];
            if (arg == "--a")
                mode = RunMode::Animate;
            else if (arg == "--s")
                mode = RunMode::StaticPPM;
            else if (arg == "--benchmark" || arg == "-b")
                mode = RunMode::Benchmark;
            else if (arg == "--r" && i + 1 < argc)
                s1 = argv[++i];
            else if (arg == "--g" && i + 1 < argc)
                s2 = argv[++i];
            else if (arg == "--b" && i + 1 < argc)
                s3 = argv[++i];
        }

        if (mode == RunMode::Benchmark) {
            BenchmarkResult res = run_benchmark(s1, s2, s3, 1280, 720);
            print_benchmark_report(res);
            return 0;
        }

        BytecodeProgram prog_r = build_shader(s1);
        BytecodeProgram prog_g = build_shader(s2);
        BytecodeProgram prog_b = build_shader(s3);

        VirtualMachine vm;

        if(mode == RunMode::StaticPPM){
            Image img(800, 800);
            for(int y=0; y<img.height(); y++){
                for(int x=0; x<img.width(); x++){
                    double u = static_cast<double>(x) / (img.width()-1);
                    double v = static_cast<double>(y) / (img.height()-1);

                    double r = vm.execute(prog_r, u, v, 0.0);
                    double g = vm.execute(prog_g, u, v, 0.0);
                    double b = vm.execute(prog_b, u, v, 0.0);

                    img.set_pixel(x, y, Color{r, g, b});
                }
            }
            img.save_ppm("output/vm_shader.ppm");
            std::cout << "Saved output/vm_shader.ppm successfully!\n";
            return 0;
        }

        const int tex_w = 400;
        const int tex_h = 400;
        ShaderWindow window(800, 800, tex_w, tex_h, "C++ Bytecode Shader Engine");

        std::vector<ShaderProgramSet> presets = {
            compile_shader_set(
                "1: Wave Interference",
                "0.5 + 0.5 * sin((x - 0.5) * (2.0 * 3.14159 * 6.0) + cos((y - 0.5) * (3.0 ^ 2 + 4.0 ^ 2) + t * 2.5))",
                "0.5 + 0.5 * cos(sqrt((x - 0.5)^2 + (y - 0.5)^2) * (10.0 * 4.0) - t * 5.0)",
                "0.5 + 0.5 * sin((x + y) * (5.0 * 4.0) + t * 3.0)"
            ),
            compile_shader_set(
                "2: Warp Tunnel",
                "0.5 + 0.5 * sin(1.5 / (sqrt((x - 0.5)^2 + (y - 0.5)^2) + 0.05) + t * 6.0)",
                "0.5 + 0.5 * cos(1.5 / (sqrt((x - 0.5)^2 + (y - 0.5)^2) + 0.05) + t * 6.0 + (x - 0.5) * (y - 0.5) * 40.0)",
                "0.25 / (abs(sqrt((x - 0.5)^2 + (y - 0.5)^2) - (0.25 + 0.1 * sin(t * 3.0))) + 0.04)"
            ),
            compile_shader_set(
                "3: Demoscene Plasma",
                "0.5 + 0.5 * sin(x * 10.0 + t * 2.0 + sin(y * 10.0 + t * 1.5))",
                "0.5 + 0.5 * sin(sqrt(((x - 0.5) + 0.25 * sin(t))^2 + ((y - 0.5) + 0.25 * cos(t * 1.3))^2) * 24.0 - t * 4.0)",
                "0.5 + 0.5 * cos((x - y) * 14.0 + sin(x * 8.0 - t * 2.5) * 2.0)"
            ),
            compile_shader_set(
                "4: Orbiting Metaballs",
                "0.06 / (sqrt((x - (0.5 + 0.25 * cos(t * 2.0)))^2 + (y - (0.5 + 0.25 * sin(t * 2.0)))^2) + 0.02)",
                "0.06 / (sqrt((x - (0.5 - 0.25 * cos(t * 2.0)))^2 + (y - (0.5 - 0.25 * sin(t * 2.0)))^2) + 0.02)",
                "0.08 / (abs(sqrt((x - (0.5 + 0.25 * cos(t * 2.0)))^2 + (y - (0.5 + 0.25 * sin(t * 2.0)))^2) - sqrt((x - (0.5 - 0.25 * cos(t * 2.0)))^2 + (y - (0.5 - 0.25 * sin(t * 2.0)))^2)) + 0.05)"
            )
        };

        ShaderProgramSet curr = presets[0];

        std::cout << "\nControls (focus OpenGL window):\n"
                  << "  [1-4]   Switch shader preset\n"
                  << "  [Space] Pause / Resume animation\n"
                  << "  [R]     Reset time (t = 0)\n"
                  << "  [H]     Hot-reload custom formulas from terminal\n"
                  << "  [Esc]   Quit\n\n";

        double prev_wall_time = window.elapsed_time();
        double last_fps_time = prev_wall_time;
        double sim_time = 0.0;
        bool paused = false;
        int frame_count = 0;

        while(!window.should_close()){
            double now = window.elapsed_time();
            double dt = now - prev_wall_time;
            prev_wall_time = now;
            if(!paused) sim_time += dt;

            switch(window.poll_action()){
                case WindowAction::Preset1     : curr = presets[0]; break;
                case WindowAction::Preset2     : curr = presets[1]; break;
                case WindowAction::Preset3     : curr = presets[2]; break;
                case WindowAction::Preset4     : curr = presets[3]; break;
                case WindowAction::TogglePause : paused = !paused ; break;
                case WindowAction::ResetTime   : sim_time = 0.0   ; break;
                case WindowAction::HotReload   :{
                    std::cout << "\n--- Hot-Reload Custom Shader ---\n";
                    std::string nr, ng, nb;
                    std::cout << "R formula: ";
                    std::getline(std::cin, nr);
                    std::cout << "G formula: ";
                    std::getline(std::cin, ng);
                    std::cout << "B formula: ";
                    std::getline(std::cin, nb);

                    try{
                        curr = compile_shader_set("Custom", nr, ng, nb);
                        std::cout << "Hot-reloaded successfully!\n";
                    }
                    catch (const std::exception& e) {
                        std::cerr << "Hot-reload failed (keeping previous shader): " << e.what() << '\n';
                    }

                    prev_wall_time = window.elapsed_time();
                    break;
                }
                case WindowAction::None : break;
            }

            for(int y=0; y<tex_h; y++){
                for(int x=0; x<tex_w; x++){
                    double u = static_cast<double>(x) / (tex_w - 1);
                    double v = static_cast<double>(y) / (tex_h - 1);

                    double r = vm.execute(curr.r, u, v, sim_time);
                    double g = vm.execute(curr.g, u, v, sim_time);
                    double b = vm.execute(curr.b, u, v, sim_time);

                    window.set_pixel(x, y, r, g, b);
                }
            }
            window.present();

            frame_count++;
            if(now - last_fps_time >= 1){
                window.set_title("Shader Engine [" + curr.name + "] | " + std::to_string(frame_count) + " FPS");
                frame_count = 0;
                last_fps_time = now;
            }
        }
    }
    catch(const std::exception& e){
        std::cerr << "Shader Error: " << e.what() << '\n';
        return 1;
    }
    return 0;
}