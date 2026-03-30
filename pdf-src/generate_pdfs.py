# This can be ran to generate PDFs for the Project.

import csv
from dotenv import dotenv_values
from pathlib import Path

# Working directory (the directory from where the python command was ran)
WORK_DIR = Path().resolve() # .resolve() gives the absolute path (C:/ or /)
# Actual directory of the generate_pdfs.py file
FILE_DIR = Path(__file__).parent.resolve()

config = dotenv_values(f"{FILE_DIR}/.env.defaults")
config |= dotenv_values(f"{FILE_DIR}/.env") # "|=" merges both dicts, and overrides with the new values if same key

algorithm_output_path = f"{WORK_DIR}/{config['ALGORITHM_OUTPUT_PATH']}"
# Code TODO
