"""Consultas virtuales: agenda, cobro en créditos, consentimiento, notas clínicas, historial.
Responsable: Alejandro.
Tablas: ver database/init/02-modulos.sql. Acceso a BD: app/db.py. Autorización: app/seguridad.py
(login_requerido, rol_requerido). Registre aquí SOLO las rutas de su módulo.
"""
from flask import Blueprint, abort, jsonify, request  # noqa: F401

from .db import confirmar, consultar, ejecutar  # noqa: F401
from .seguridad import login_requerido, rol_requerido, usuario_actual  # noqa: F401

bp = Blueprint("consultas", __name__, url_prefix="/api/consultas")

# TODO (Alejandro): endpoints del módulo.
