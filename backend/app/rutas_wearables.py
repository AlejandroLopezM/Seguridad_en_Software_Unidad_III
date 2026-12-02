"""Wearables: vincular dispositivo, importar y consultar métricas (API externa).
Responsable: Carlos.
Tablas: ver database/init/02-modulos.sql. Acceso a BD: app/db.py. Autorización: app/seguridad.py
(login_requerido, rol_requerido). Registre aquí SOLO las rutas de su módulo.
"""
from flask import Blueprint, abort, jsonify, request  # noqa: F401

from .db import confirmar, consultar, ejecutar  # noqa: F401
from .seguridad import login_requerido, rol_requerido, usuario_actual  # noqa: F401

bp = Blueprint("wearables", __name__, url_prefix="/api/wearables")

# TODO (Carlos): endpoints del módulo.
