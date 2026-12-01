# Ficha de entrega

> Diligencie esta ficha antes de generar el ZIP con `scripts/empaquetar.py`.
> El grupo auditor la usará para levantar y probar su aplicación.

## Datos del grupo

- **Grupo:** <!-- p. ej. grupo03 (solo letras, números, - y _) -->
- **Integrantes:** Esteban Giovanny Garay Cano, Alejandro Miguel Lopez Castaneda, Samuel Giovanni Colmenares Patino, Carlos Sebastian Castillo Silva, Jorge Andres Ayala
- **Caso:** healthsync
- **Versión entregada:** <!-- commit o etiqueta, si usan git -->
- **Fecha:** <!-- AAAA-MM-DD -->

## Cómo levantar la aplicación

Por defecto basta con seguir `GUIA_AUDITOR.md`. Indique aquí cualquier paso adicional, o escriba "Ninguno".

## Cuentas de prueba

Todas usan la contraseña `SEED_PASSWORD` del `.env`, salvo el administrador, que usa `ADMIN_PASSWORD`. Incluya al menos dos cuentas por rol.

| Rol | Correo | Datos semilla asociados |
|---|---|---|
| admin | (valor de `ADMIN_EMAIL`) | |
| paciente | paciente1@healthsync.test | 100 créditos |
| paciente | paciente2@healthsync.test | 100 créditos |
| profesional | profesional1@healthsync.test | Medicina general |
| profesional | profesional2@healthsync.test | Medicina general |
| profesional (pendiente, sin tarjeta) | profesional.pendiente@healthsync.test | Solicitud para probar el panel admin; no puede ingresar hasta ser aprobada |

Códigos de referido de las cuentas semilla: `SEMILLA<id>` (por ejemplo, `paciente1@healthsync.test` usa `SEMILLA02`). Úselos en el campo "código de referido" del registro.

## Estado de los módulos

| Módulo | Estado (completo / parcial / no implementado) | Observaciones |
|---|---|---|
| Registro y verificación (20%) + robot de validación | completo | Esteban. Registro con fecha de nacimiento y tarjeta (PNG/JPEG ≤ 5 MB), panel admin (`/admin`), referidos y canje (`/referidos`), robot cada 60 s. El robot valida solo profesionales con tarjeta, especialidad y mayores de 18; los demás quedan para el administrador. |
| Wearables (10%) | no implementado | Responsable: Carlos |
| Consultas virtuales (30%) | no implementado | Responsable: Alejandro |
| Alertas programadas (30%) + robot de monitoreo | no implementado | Responsable: Samuel |
| Transferencias de crédito (10%) | no implementado | Responsable: Carlos |

## Limitaciones conocidas

<!-- Lo que saben que no funciona o que quedó pendiente. -->
