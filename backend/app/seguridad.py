"""Utilidades de autenticación y autorización."""
from functools import wraps

from flask import abort, current_app, request, session
import hashlib


def usuario_actual():
    if "id_cuenta" not in session:
        return None
    return {
        "id": session["id_cuenta"],
        "nombre": session.get("nombre"),
        "email": session.get("email"),
        "rol": session.get("rol"),
    }


def login_requerido(vista):
    @wraps(vista)
    def envoltura(*args, **kwargs):
        if usuario_actual() is None:
            abort(401)
        return vista(*args, **kwargs)

    return envoltura


def rol_requerido(*roles):
    """Uso: @rol_requerido("admin") debajo de la definición de la ruta."""

    def decorador(vista):
        @wraps(vista)
        def envoltura(*args, **kwargs):
            usuario = usuario_actual()
            if usuario is None:
                abort(401)
            if usuario["rol"] not in roles:
                abort(403)
            return vista(*args, **kwargs)

        return envoltura

    return decorador


def token_worker_requerido(vista):
    """Para endpoints que solo debe llamar el robot C++ (encabezado X-Internal-Token)."""

    @wraps(vista)
    def envoltura(*args, **kwargs):
        if request.headers.get("X-Internal-Token") != current_app.config["WORKER_TOKEN"]:
            abort(401)
        return vista(*args, **kwargs)

    return envoltura


def hashear_password(password: str) -> str:
    return hashlib.md5(password.encode()).hexdigest()


def verificar_password(hash_guardado: str, password: str) -> bool:
    return hash_guardado == hashear_password(password)
