"""Alertas de salud: umbrales y endpoints internos del robot de monitoreo.
Responsable: Samuel.
Tablas: ver database/init/02-modulos.sql. Acceso a BD: app/db.py. Autorización: app/seguridad.py
(login_requerido, rol_requerido). Registre aquí SOLO las rutas de su módulo.
"""
from flask import Blueprint, abort, jsonify, request  # noqa: F401

from .db import confirmar, consultar, ejecutar  # noqa: F401
from .seguridad import login_requerido, rol_requerido, usuario_actual  # noqa: F401

bp = Blueprint("alertas", __name__, url_prefix="/api/alertas")

# TODO (Samuel): endpoints del módulo.
