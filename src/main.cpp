#include <iostream>
#include <string>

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

        int frame_count = 0;
        double last_fps_time = window.elapsed_time();

        while(!window.should_close()){
            double t = window.elapsed_time();

            for(int y=0; y<tex_h; y++){
                for(int x=0; x<tex_w; x++){
                    double u = static_cast<double>(x) / (tex_w - 1);
                    double v = static_cast<double>(y) / (tex_h - 1);

                    double r = vm.execute(prog_r, u, v, t);
                    double g = vm.execute(prog_g, u, v, t);
                    double b = vm.execute(prog_b, u, v, t);

                    window.set_pixel(x, y, r, g, b);
                }
            }
            window.present();

            frame_count++;
            if(t - last_fps_time >= 1){
                window.set_title("C++ Bytecode Shader Engine | " + std::to_string(frame_count) + " FPS");
                frame_count = 0;
                last_fps_time = t;
            }
        }
    }
    catch(const std::exception& e){
        std::cerr << "Shader Error: " << e.what() << '\n';
        return 1;
    }
    return 0;
}