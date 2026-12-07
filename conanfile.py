from conan import ConanFile


class Dependencies(ConanFile):
    settings = "os", "compiler", "build_type", "arch"
    requires = (
        # "qt/6.6.2",
        "muparser/2.3.4",
        "catch2/3.7.1",
    )
    generators = "CMakeDeps", "CMakeToolchain"

    def requirements(self):
        self.requires("brotli/1.1.1", override=True)

    # default_options = {
    #     "qt/*:shared": True,
    #     "qt/*:with_quickcontrols2": True,
    #     "qt/*:with_charts": True,
    #     "qt/*:with_pq": False,
    #     "qt/*:with_odbc": False,
    #     "qt/*:with_mysql": False,
    #     "qt/*:with_sqlite3": False,
    # }
