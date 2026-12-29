import os

import lit.formats

config.name = "mlir-closure"
config.test_format = lit.formats.ShTest(True)
config.suffixes = [".mlir"]
config.test_source_root = os.path.dirname(__file__)
config.test_exec_root = os.path.join(config.closure_obj_root, "test")

config.environment["PATH"] = os.pathsep.join(
    [
        config.closure_obj_root,
        os.environ.get("PATH", ""),
    ]
)

config.substitutions.append(
    ("%closure-opt", os.path.join(config.closure_obj_root, "mlir-closure-opt"))
)
config.substitutions.append(("%FileCheck", config.filecheck_path))
