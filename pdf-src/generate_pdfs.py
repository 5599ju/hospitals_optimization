# Run from:  python pdf-src/generate_pdfs.py

import csv
import json
import math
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

from reportlab.lib.pagesizes import A4
from reportlab.lib import colors
from reportlab.lib.units import cm
from reportlab.lib.styles import getSampleStyleSheet, ParagraphStyle
from reportlab.lib.enums import TA_CENTER
from reportlab.platypus import (
    SimpleDocTemplate, Paragraph, PageBreak, Spacer,
    Table, TableStyle, HRFlowable, Image,
)
from reportlab.platypus.flowables import Flowable
from reportlab.pdfgen import canvas as rl_canvas

# absolute paths
FILE_DIR = Path(__file__).parent.resolve()
ROOT_DIR = FILE_DIR.parent

OUTPUT_PDF       = ROOT_DIR / "output" / "output.pdf"
ALGO_RESULT_PATH = ROOT_DIR / "output" / "output.csv"        # généré par le C
CITIES_CSV_PATH  = ROOT_DIR / "data"   / "communes-france-metropole-2025.csv"
GEOJSON_PATH     = ROOT_DIR / "data"   / "departements.geojson"
LOGO_PATH        = ROOT_DIR / "data"   / "logo.png"
MAP_PATH         = ROOT_DIR / "output" / "output_map.png"

OUTPUT_PDF.parent.mkdir(parents=True, exist_ok=True)

C_DARK   = colors.HexColor("#0d1b2a")
C_NAVY   = colors.HexColor("#1a3358")
C_BLUE   = colors.HexColor("#2c5f8a")
C_LIGHT  = colors.HexColor("#e8eef4")
C_WHITE  = colors.white
C_GREY   = colors.HexColor("#8899aa")
C_RULE   = colors.HexColor("#c0ccd8")

C_MAP_BG      = colors.HexColor("#dde8f0")
C_DEPT_FILL   = colors.HexColor("#f5f0e6")
C_DEPT_STROKE = C_GREY
C_CITY        = colors.HexColor("#99aabb")
C_HOSPITAL    = C_BLUE
C_CHRU        = colors.HexColor("#c0392b")
C_DESERT      = colors.HexColor("#e67e22")

TOTAL_POP = 65141355
PAGE_W, PAGE_H = A4
MARGIN = 1.8*cm


def make_styles():
    S = getSampleStyleSheet()
    def ps(name, parent="Normal", **kw):
        return ParagraphStyle(name, parent=S[parent], **kw)
    return {
        "cover_title":   ps("ct", "Title",
            fontSize=28, leading=34, textColor=C_DARK,
            alignment=TA_CENTER, spaceAfter=8, fontName="Helvetica-Bold"),
        "cover_sub":     ps("cs",
            fontSize=14, leading=20, textColor=C_BLUE,
            alignment=TA_CENTER, spaceAfter=4),
        "cover_authors": ps("ca",
            fontSize=11, leading=16, textColor=C_GREY,
            alignment=TA_CENTER),
        "cover_meta":    ps("cm",
            fontSize=8.5, leading=12, textColor=C_GREY,
            alignment=TA_CENTER),
        "section":       ps("se", "Heading1",
            fontSize=13, leading=17, textColor=C_NAVY,
            spaceBefore=10, spaceAfter=4, fontName="Helvetica-Bold"),
        "subsection":    ps("ss", "Heading2",
            fontSize=10, leading=14, textColor=C_BLUE,
            spaceBefore=6, spaceAfter=3, fontName="Helvetica-Bold"),
        "normal":        ps("no",
            fontSize=9, leading=13, textColor=C_DARK),
        "small":         ps("sm",
            fontSize=7.5, leading=11, textColor=C_GREY),
        "caption":       ps("cp",
            fontSize=7.5, leading=11, textColor=C_GREY,
            alignment=TA_CENTER, spaceAfter=4),
        "table_h":       ps("th",
            fontSize=7.5, leading=10, textColor=C_WHITE,
            alignment=TA_CENTER, fontName="Helvetica-Bold"),
        "table_c":       ps("tc",
            fontSize=7.5, leading=10, textColor=C_DARK,
            alignment=TA_CENTER),
    }


def load_csv(algo_path, cities_path):
    """
    Fusionne output.csv (résultats algo, indexé par ligne)
    avec communes-france-metropole-2025.csv (données INSEE, indexé par ligne)
    """

    insee = []
    with open(cities_path, newline="", encoding="utf-8") as f:
        reader = csv.DictReader(f)
        for row in reader:
            insee.append({
                "name":            row["nom_ville"],
                "lat":             float(row["latitude"]),
                "lon":             float(row["longitude"]),
                "population":      int(row["population"]),
                "department":      str(int(row["code_departement"])),  # "1" -> "1"
                "department_name": row["nom_departement"],
            })

    # Charger les résultats de l'algorithme
    # Colonnes : has_hospital, hospital_type, beds, is_desert, population
    algo = []
    with open(algo_path, newline="", encoding="utf-8") as f:
        reader = csv.DictReader(f)
        for row in reader:
            algo.append({
                "has_hospital":  int(row["has_hospital"]),
                "hospital_type": row["hospital_type"],
                "beds":          int(row["beds"]),
                "is_desert":     int(row["is_desert"]),
            })

    if len(insee) != len(algo):
        print(f"  ATTENTION : {len(insee)} villes INSEE vs {len(algo)} lignes algo")

    # Fusion par indice
    rows = []
    for i, (city, result) in enumerate(zip(insee, algo)):
        rows.append({**city, **result})

    return rows

def load_geojson(path):
    with open(path, encoding="utf-8") as f:
        return json.load(f)

def dept_summary(rows):
    depts = {}
    for r in rows:
        k = r["department"]
        if k not in depts:
            depts[k] = {"code": k, "name": r.get("department_name", k),
                        "pop": 0, "nb_hop": 0, "nb_chru": 0,
                        "beds": 0, "desert_pop": 0, "desert_cities": 0}
        d = depts[k]
        d["pop"]  += r["population"]
        d["beds"] += r["beds"]
        if r["hospital_type"] == "hôpital": d["nb_hop"]  += 1
        if r["hospital_type"] == "CHRU":     d["nb_chru"] += 1
        if r["is_desert"]:
            d["desert_pop"]    += r["population"]
            d["desert_cities"] += 1
    result = sorted(depts.values(), key=lambda d: d["desert_pop"] / max(d["pop"], 1))
    for d in result:
        d["beds_per_1k"] = 1000 * d["beds"] / max(d["pop"], 1)
        d["desert_pct"]  = 100  * d["desert_pop"] / max(d["pop"], 1)
    return result


class NumberedCanvas(rl_canvas.Canvas):
    def __init__(self, *a, **kw):
        super().__init__(*a, **kw)
        self._pages = []

    def showPage(self):
        self._pages.append(dict(self.__dict__))
        self._startPage()

    def save(self):
        total = len(self._pages)
        for i, state in enumerate(self._pages):
            self.__dict__.update(state)
            if i > 0:
                self._footer(i + 1, total)
            super().showPage()
        super().save()

    def _footer(self, n, total):
        self.saveState()
        self.setFont("Helvetica", 6.5)
        self.setFillColor(C_BLUE)
        y = 1.1 * cm
        self.drawString(MARGIN, y,
            "Couverture médicale — France métropolitaine hors Corse  ·  Projet Pluridisciplinaire S2")
        self.drawRightString(PAGE_W - MARGIN, y, f"{n} / {total}")
        self.setLineWidth(0.4)
        self.line(MARGIN, y + 0.45*cm, PAGE_W - MARGIN, y + 0.45*cm)
        self.restoreState()


# Map: outlines and points with geojson
class MapFlowable(Flowable):
    def __init__(self, geojson, rows, width, height,
                 dept_filter=None, show_legend=True):
        super().__init__()
        self.geojson     = geojson
        self.rows        = rows
        self.width       = width
        self.height      = height
        self.dept_filter = dept_filter
        self.show_legend = show_legend

        feats = geojson["features"]
        if dept_filter:
            dept_filter_norm = dept_filter.zfill(2)
            feats = [f for f in feats if f["properties"]["code"] == dept_filter_norm]
        else:
            feats = [f for f in feats if f["properties"]["code"] not in ("2A", "2B")]

        self._feats = feats
        lons, lats = [], []
        for feat in feats:
            for pt in self._iter_pts(feat["geometry"]):
                lons.append(pt[0]); lats.append(pt[1])

        if not lons:
            self._lon0, self._lon1 = -5.1, 9.6
            self._lat0, self._lat1 = 41.3, 51.1
        else:
            pad = 0.3 if dept_filter else 0.1
            self._lon0 = min(lons) - pad; self._lon1 = max(lons) + pad
            self._lat0 = min(lats) - pad; self._lat1 = max(lats) + pad

    @staticmethod
    def _iter_pts(geom):
        t, coords = geom["type"], geom["coordinates"]
        if t == "Polygon":
            for ring in coords: yield from ring
        elif t == "MultiPolygon":
            for poly in coords:
                for ring in poly: yield from ring

    def _proj(self, lon, lat):
        x = (lon - self._lon0) / (self._lon1 - self._lon0) * self.width
        y = (lat - self._lat0) / (self._lat1 - self._lat0) * self.height
        return x, y

    def _draw_star(self, c, cx, cy, r):
        pts = []
        for i in range(10):
            a = math.pi/2 + i*math.pi/5
            rad = r if i%2==0 else r*0.42
            pts += [cx + rad*math.cos(a), cy + rad*math.sin(a)]
        p = c.beginPath()
        p.moveTo(pts[0], pts[1])
        for i in range(2, len(pts), 2): p.lineTo(pts[i], pts[i+1])
        p.close()
        c.drawPath(p, fill=1, stroke=1)
        
    def _draw_triangle(self, c, cx, cy, r):
        pts = [cx, cy+r, cx-r*0.87, cy-r*0.5, cx+r*0.87, cy-r*0.5]
        p = c.beginPath()
        p.moveTo(pts[0], pts[1])
        for i in range(2, len(pts), 2): p.lineTo(pts[i], pts[i+1])
        p.close()
        c.setFillColor(C_DESERT)
        c.drawPath(p, fill=1, stroke=1)

    def draw(self):
        c = self.canv

        # Fond
        c.setFillColor(C_MAP_BG)
        c.rect(0, 0, self.width, self.height, fill=1, stroke=0)

        # Contours
        c.setLineWidth(0.5)
        for feat in self._feats:
            geom = feat["geometry"]
            code = feat["properties"]["code"]
            dept_filter_norm = self.dept_filter.zfill(2) if self.dept_filter else None
            hl = (dept_filter_norm is not None and code == dept_filter_norm)
            c.setFillColor(C_DEPT_FILL)
            c.setStrokeColor(C_DEPT_STROKE)
            polys = (geom["coordinates"] if geom["type"]=="MultiPolygon"
                     else [geom["coordinates"]])
            for poly in polys:
                for ring in poly:
                    if len(ring) < 3: continue
                    pts = [self._proj(p[0], p[1]) for p in ring]
                    path = c.beginPath()
                    path.moveTo(*pts[0])
                    for pt in pts[1:]: path.lineTo(*pt)
                    path.close()
                    c.drawPath(path, fill=1, stroke=1)

        dept_rows = ([r for r in self.rows if r["department"] == self.dept_filter]
                     if self.dept_filter else self.rows)

        cities    = [r for r in dept_rows if not r["has_hospital"] and not r["is_desert"]]
        deserts   = [r for r in dept_rows if r["is_desert"]]
        hospitals = [r for r in dept_rows if r["hospital_type"] == "hôpital"]
        chrus     = [r for r in dept_rows if r["hospital_type"] == "CHRU"]

        r_city = 1.0 if self.dept_filter else 0.55
        c.setFillColor(C_CITY)
        for r in cities:
            x, y = self._proj(r["lon"], r["lat"])
            if 0 <= x <= self.width and 0 <= y <= self.height:
                c.circle(x, y, r_city, fill=1, stroke=0)

        r_des = 2.0 if self.dept_filter else 1.1
        c.setStrokeColor(C_DESERT); c.setLineWidth(0.7)
        for r in deserts:
            x, y = self._proj(r["lon"], r["lat"])
            if 0 <= x <= self.width and 0 <= y <= self.height:
                self._draw_triangle(c, x, y, r_des)

        r_hop = 3.5 if self.dept_filter else 2.2
        c.setFillColor(C_HOSPITAL); c.setStrokeColor(C_WHITE); c.setLineWidth(0.5)
        for r in hospitals:
            x, y = self._proj(r["lon"], r["lat"])
            if 0 <= x <= self.width and 0 <= y <= self.height:
                c.circle(x, y, r_hop, fill=1, stroke=1)

        r_chru = 10 if self.dept_filter else 7.0
        c.setFillColor(C_CHRU); c.setStrokeColor(C_WHITE); c.setLineWidth(0.5)
        for r in chrus:
            x, y = self._proj(r["lon"], r["lat"])
            if 0 <= x <= self.width and 0 <= y <= self.height:
                self._draw_star(c, x, y, r_chru)

        if self.show_legend:
            self._legend(c)

        c.setStrokeColor(C_RULE); c.setLineWidth(0.6)
        c.rect(0, 0, self.width, self.height, fill=0, stroke=1)

    def _legend(self, c):
        items = [(C_CITY,"circle","Commune"),
                 (C_DESERT,"triangle","Désert médical"),
                 (C_HOSPITAL,"circle","Hôpital"),
                 (C_CHRU,"star","C.H.R.U.")]
        bw, bh = 92, 14*len(items)+10
        bx, by = 5, 5
        c.setFillColor(colors.Color(1,1,1,0.88))
        c.setStrokeColor(C_RULE); c.setLineWidth(0.4)
        c.roundRect(bx, by, bw, bh, 3, fill=1, stroke=1)
        c.setFont("Helvetica", 6.5)
        for i, (col, shape, label) in enumerate(items):
            ix = bx+9; iy = by+bh-14-i*14
            if shape == "circle":
                c.setFillColor(col)
                c.circle(ix, iy+3, 3.5, fill=1, stroke=0)
            elif shape == "triangle":
                c.setStrokeColor(col);
                self._draw_triangle(c, ix, iy+3, 4)
            elif shape == "star":
                c.setFillColor(col); c.setStrokeColor(C_WHITE); c.setLineWidth(0.3)
                self._draw_star(c, ix, iy+3, 4.5)
            c.setFillColor(C_DARK)
            c.drawString(ix+8, iy+1, label)

    def wrap(self, *args):
        return self.width, self.height



def make_table(data, col_widths, S, zebra=True, header_bg=None):
    if header_bg is None:
        header_bg = C_BLUE
    header = [Paragraph(str(h), S["table_h"]) for h in data[0]]
    body   = [[Paragraph(str(cell), S["table_c"]) for cell in row]
              for row in data[1:]]
    t = Table([header]+body, colWidths=col_widths, repeatRows=1)
    style = [
        ("BACKGROUND",   (0,0),(-1,0), header_bg),
        ("GRID",         (0,0),(-1,-1), 0.3, C_RULE),
        ("VALIGN",       (0,0),(-1,-1), "MIDDLE"),
        ("TOPPADDING",   (0,0),(-1,-1), 2.5),
        ("BOTTOMPADDING",(0,0),(-1,-1), 2.5),
        ("LEFTPADDING",  (0,0),(-1,-1), 4),
        ("RIGHTPADDING", (0,0),(-1,-1), 4),
    ]
    if zebra:
        for i in range(1, len(body)+1):
            bg = C_LIGHT if i%2==0 else C_WHITE
            style.append(("BACKGROUND",(0,i),(-1,i), bg))
    t.setStyle(TableStyle(style))
    return t

def fmt(n):
    return f"{int(n):,}".replace(",", " ")


# Cover page
def build_cover(story, S, rows, geojson):
    story.append(Spacer(1, 2.0*cm))

    if LOGO_PATH.exists():
        logo = Image(str(LOGO_PATH), width=5*cm, height=1.5*cm)
        logo.hAlign = "CENTER"
        story.append(logo)
        story.append(Spacer(1, 0.8*cm))

    story.append(HRFlowable(width="70%", thickness=2,
                             color=C_BLUE, hAlign="CENTER", spaceAfter=16))
    story.append(Paragraph("Projet Multidisciplinaire E3 S2", S["cover_title"]))
    story.append(Spacer(1, 0.3*cm))
    story.append(Paragraph(
        "Couverture médicale de la France<br/>métropolitaine hors Corse",
        S["cover_sub"]))
    story.append(HRFlowable(width="70%", thickness=2,
                             color=C_BLUE, hAlign="CENTER", spaceAfter=16))
    if MAP_PATH.exists():
        img = Image(str(MAP_PATH), width=10*cm, height=7*cm)
        img.hAlign = "CENTER"
        story.append(img)
        story.append(Spacer(1, 0.8*cm))
        
    # Stats
    nb_hop  = sum(1 for r in rows if r["hospital_type"]=="hôpital")
    nb_chru = sum(1 for r in rows if r["hospital_type"]=="CHRU")
    des_pop = sum(r["population"] for r in rows if r["is_desert"])
    beds    = sum(r["beds"] for r in rows)
    stats_data = [
        ["Totale population française",     fmt(TOTAL_POP)],
        ["Hôpitaux (hors CHRU)",           fmt(nb_hop)],
        ["C.H.R.U.",                       fmt(nb_chru)],
        ["Habitants en désert médical",
         f"{fmt(des_pop)}  ({100*des_pop/TOTAL_POP:.2f} %)"],
        ["Total de lits",
         f"{fmt(beds)}  ({1000*beds/TOTAL_POP:.2f} / 1 000 hab.)"],
    ]
    t = Table(stats_data, colWidths=[6.5*cm, 6*cm])
    t.setStyle(TableStyle([
        ("FONTNAME",      (0,0),(0,-1), "Helvetica-Bold"),
        ("FONTSIZE",      (0,0),(-1,-1), 8.5),
        ("TEXTCOLOR",     (0,0),(0,-1), C_NAVY),
        ("TEXTCOLOR",     (1,0),(1,-1), C_DARK),
        ("ALIGN",         (0,0),(0,-1), "RIGHT"),
        ("ALIGN",         (1,0),(1,-1), "LEFT"),
        ("TOPPADDING",    (0,0),(-1,-1), 3),
        ("BOTTOMPADDING", (0,0),(-1,-1), 3),
        ("LINEBELOW",     (0,0),(-1,-2), 0.3, C_RULE),
    ]))
    t.hAlign = "CENTER"
    story.append(t)

    story.append(Spacer(1, 1.0*cm))
    story.append(HRFlowable(width="50%", thickness=1,
                             color=C_RULE, hAlign="CENTER", spaceAfter=12))
    story.append(Paragraph(
        "LEVET Rudy &nbsp;·&nbsp; MOGULJAK Tom &nbsp;·&nbsp; "
        "SAYE BABU Simon &nbsp;·&nbsp; ZHAN Julie",
        S["cover_authors"]))
    story.append(Spacer(1, 0.4*cm))
    story.append(Paragraph(
        "Année scolaire 2025-2026", S["cover_meta"]))
    story.append(Spacer(1, 0.4*cm))
    story.append(Paragraph(
        "Source de données : INSEE — Communes de France métropolitaine 2025",
        S["cover_meta"]))
    story.append(PageBreak())



def build_map_page(story, S, rows, geojson, depts):
    story.append(Paragraph("Implantation hospitalière sur le plan national", S["section"]))
    story.append(HRFlowable(width="100%", thickness=0.6,
                             color=C_RULE, spaceAfter=8))

    map_w = PAGE_W - 2*MARGIN
    map_h = map_w * 0.90
    story.append(MapFlowable(geojson, rows, map_w, map_h))
    story.append(Paragraph(
        "Fig. 1 — Implantation hospitalière sur la France métropolitaine (hors Corse). ",
        S["caption"]))

    story.append(Spacer(1, 0.5*cm))
    story.append(Paragraph(
        "Tableau récapitulatif par département "
        "— classement par taux d'habitants en désert médical (ordre croissant)",
        S["subsection"]))

    cw = [1.2*cm, 4.5*cm, 2.2*cm, 1.5*cm, 1.3*cm, 2.0*cm, 2.0*cm, 2.2*cm, 2.2*cm]
    data = [["Dép.", "Nom", "Population", "Hôp.", "CHRU",
              "Lits totaux", "Lits/1 000", "Hab. désert", "% désert"]]
    for d in depts:
        data.append([d["code"], d["name"], fmt(d["pop"]),
                     str(d["nb_hop"]), str(d["nb_chru"]),
                     fmt(d["beds"]), f"{d['beds_per_1k']:.2f}",
                     fmt(d["desert_pop"]), f"{d['desert_pct']:.1f} %"])
    t = make_table(data, cw, S)
    story.append(t)
    story.append(PageBreak())



def build_dept_pages(story, S, rows, geojson, depts):
    for d in depts:
        code      = d["code"]
        name      = d["name"]
        dept_rows = [r for r in rows if r["department"] == code]

        story.append(Paragraph(f"Département {code} — {name}", S["section"]))
        story.append(HRFlowable(width="100%", thickness=0.6,
                                 color=C_RULE, spaceAfter=4))

        # Table
        story.append(Paragraph(
            f"Tableau récapitulatif du département {code} — {name}", S["subsection"]
        ))
        cw_q = [(PAGE_W - 2*MARGIN) / 7] * 7
        quick = [
            ["Population","Hôpitaux","C.H.R.U.","Lits totaux",
             "Lits/1 000 hab.","Communes désert","Habitants désert"],
            [fmt(d["pop"]), str(d["nb_hop"]), str(d["nb_chru"]),
             fmt(d["beds"]), f"{d['beds_per_1k']:.2f}",
             str(d["desert_cities"]),
             f"{fmt(d['desert_pop'])} ({d['desert_pct']:.1f} %)"],
        ]
        story.append(make_table(quick, cw_q, S, header_bg=C_BLUE))
        story.append(Spacer(1, 0.3*cm))

        # Carte
        map_w = PAGE_W - 2*MARGIN
        map_h = min(map_w * 0.8, 10*cm)
        story.append(MapFlowable(geojson, dept_rows, map_w, map_h,
                                  dept_filter=code))
        story.append(Paragraph(
            f"Carte du département {code} — {name}. ",
            S["caption"]))

        # Hôpitaux
        hops = sorted([r for r in dept_rows if r["has_hospital"]],
                      key=lambda r: -r["population"])
        if hops:
            story.append(Paragraph(
                f"Implantation par commune ({len(hops)} établissements)",
                S["subsection"]))
            cw_h = [6.5*cm, 2.5*cm, 2.8*cm, 2.8*cm]
            h_data = [["Ville","Type","Population","Lits"]]
            for r in hops:
                h_data.append([r["name"], r["hospital_type"],
                                fmt(r["population"]), fmt(r["beds"])])
            story.append(make_table(h_data, cw_h, S))

        # Déserts
        deserts = sorted([r for r in dept_rows if r["is_desert"]],
                         key=lambda r: -r["population"])
        if deserts:
            story.append(Paragraph(
                f"Communes en désert médical "
                f"({len(deserts)} communes · {fmt(d['desert_pop'])} hab.)",
                S["subsection"]))
            show = deserts[:20]
            cw_d = [9.5*cm, 5*cm]
            d_data = [["Commune","Population"]]
            for r in show:
                d_data.append([r["name"], fmt(r["population"])])
            if len(deserts) > 20:
                d_data.append([f"… et {len(deserts)-20} autres communes",""])
            story.append(make_table(d_data, cw_d, S))

        story.append(PageBreak())



def main():
    print(f"[1/5] Chargement CSV : {CITIES_CSV_PATH}")
    if not CITIES_CSV_PATH.exists():
        print(f"  ERREUR : {CITIES_CSV_PATH} introuvable")
        print("  Lancez d'abord l'algorithme C (make run) pour générer output/output.csv")
        return

    rows = load_csv(ALGO_RESULT_PATH, CITIES_CSV_PATH)
    print(f"       {len(rows)} communes · "
          f"{sum(r['has_hospital'] for r in rows)} établissements")

    print(f"[2/5] Chargement GeoJSON : {GEOJSON_PATH}")
    if not GEOJSON_PATH.exists():
        print(f"  ERREUR : {GEOJSON_PATH} introuvable")
        return
    geojson = load_geojson(GEOJSON_PATH)

    print("[3/5] Résumés par département…")
    depts = dept_summary(rows)

    print("[4/5] Composition…")
    S = make_styles()
    doc = SimpleDocTemplate(
        str(OUTPUT_PDF), pagesize=A4,
        leftMargin = 1.0*cm, rightMargin = 1.0*cm,
        topMargin =1.5*cm, bottomMargin = 1.5*cm,
        title="Couverture médicale — Projet multidisciplinaire E3 S2",
        author="Rudy · Tom · Simon · Julie",
    )
    story = []
    build_cover(story, S, rows, geojson)
    build_map_page(story, S, rows, geojson, depts)
    build_dept_pages(story, S, rows, geojson, depts)

    print("[5/5] Rendu PDF…")
    doc.build(story, canvasmaker=NumberedCanvas)
    print(f"\n  Rapport généré : {OUTPUT_PDF}")


if __name__ == "__main__":
    main()
