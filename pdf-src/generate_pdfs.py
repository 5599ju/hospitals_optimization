from pathlib import Path
from dotenv import dotenv_values
import pandas as pd

from reportlab.platypus import (
    SimpleDocTemplate,
    Paragraph,
    Spacer,
    PageBreak,
    Table
)

from reportlab.lib.styles import getSampleStyleSheet

# Working directory (the directory from where the python command was ran)
WORK_DIR = Path().resolve() # .resolve() gives the absolute path (C:/ or /)
# Actual directory of the generate_pdfs.py file
FILE_DIR = Path(__file__).parent.resolve()

config = dotenv_values(f"{FILE_DIR}/.env.defaults")
config |= dotenv_values(f"{FILE_DIR}/.env") # "|=" merges both dicts, and overrides with the new values if same key

output_pdf = f"{WORK_DIR}/{config['ALGORITHM_OUTPUT_PATH']}"


styles = getSampleStyleSheet()

doc = SimpleDocTemplate(output_pdf)

story = []


story.append(
    Paragraph(
        "Projet Multidisciplinaire S2",
        styles["Title"]
    )
)

story.append(
    Paragraph(
        "Couverture médicale de la France métropolitaine",
        styles["Heading2"]
    )
)

story.append(
    Paragraph(
        "LEVET Rudy - MOGULJAK Tom - SAYE BABU Simon - ZHAN Julie",
        styles["Normal"]
    )
)

story.append(Spacer(1, 20))

story.append(PageBreak())

data = [
    ["Fitness", "À compléter"],
    ["Nombre d'hôpitaux", "À compléter"],
    ["Nombre de CHRU", "À compléter"],
]

story.append(Table(data))

doc.build(story)

print(f"PDF créé : {output_pdf}")