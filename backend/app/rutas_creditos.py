"""Créditos: saldo, movimientos y transferencias entre usuarios.
Responsable: Carlos.
Tablas: ver database/init/02-modulos.sql. Acceso a BD: app/db.py. Autorización: app/seguridad.py
(login_requerido, rol_requerido). Registre aquí SOLO las rutas de su módulo.
"""
from flask import Blueprint, abort, jsonify, request  # noqa: F401

from .db import confirmar, consultar, ejecutar  # noqa: F401
from .seguridad import login_requerido, rol_requerido, usuario_actual  # noqa: F401

bp = Blueprint("creditos", __name__, url_prefix="/api/creditos")

# TODO (Carlos): endpoints del módulo.
