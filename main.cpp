#include "widget.h"

#include <QApplication>

#include <spdlog/spdlog.h>
#include <spdlog/sinks/basic_file_sink.h>
#include <spdlog/sinks/stdout_color_sinks.h>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    auto console_logger = spdlog::stdout_color_mt("console");
    spdlog::set_default_logger(console_logger);
    spdlog::set_level(spdlog::level::debug);

    spdlog::info("Starting application");

    Widget w;
    w.show();
    return a.exec();
}
