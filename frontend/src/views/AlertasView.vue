<script setup>
import { computed, onMounted, ref } from "vue";
import { api } from "@/api";

const metricas = [
  { valor: "heart-rate", etiqueta: "Frecuencia cardíaca", unidad: "bpm" },
  { valor: "step-count", etiqueta: "Conteo de pasos", unidad: "pasos" },
  { valor: "oxygen-saturation", etiqueta: "Saturación de oxígeno", unidad: "%" },
  { valor: "sleep-duration", etiqueta: "Duración del sueño", unidad: "horas" },
];

const alertas = ref([]);
const historial = ref([]);
const formulario = ref({
  metrica: "heart-rate",
  operador: "mayor",
  umbral: null,
  notificar_profesional: false,
  profesional_id: null,
});
const cargando = ref(false);
const mensaje = ref("");
const error = ref("");

const formularioValido = computed(
  () =>
    formulario.value.umbral !== null &&
    formulario.value.umbral !== "" &&
    (!formulario.value.notificar_profesional || Number(formulario.value.profesional_id) > 0),
);

function nombreMetrica(metrica) {
  return metricas.find((item) => item.valor === metrica)?.etiqueta || metrica;
}

function condicion(alerta) {
  return alerta.operador === "mayor" ? "Mayor que" : "Menor que";
}

function fechaLegible(valor) {
  if (!valor) return "";
  const fecha = new Date(valor);
  return Number.isNaN(fecha.getTime()) ? valor : fecha.toLocaleString();
}

async function cargar() {
  cargando.value = true;
  error.value = "";
  try {
    const datos = await api("/alertas");
    alertas.value = datos.alertas;
    historial.value = datos.historial;
  } catch (e) {
    error.value = e.message;
  } finally {
    cargando.value = false;
  }
}

async function crear() {
  if (!formularioValido.value) return;
  cargando.value = true;
  mensaje.value = "";
  error.value = "";
  try {
    const cuerpo = {
      metrica: formulario.value.metrica,
      operador: formulario.value.operador,
      umbral: Number(formulario.value.umbral),
      notificar_profesional: formulario.value.notificar_profesional,
      profesional_id: formulario.value.notificar_profesional
        ? Number(formulario.value.profesional_id)
        : null,
    };
    const datos = await api("/alertas", { metodo: "POST", cuerpo });
    alertas.value = [datos.alerta, ...alertas.value];
    formulario.value.umbral = null;
    formulario.value.notificar_profesional = false;
    formulario.value.profesional_id = null;
    mensaje.value = "Alerta creada correctamente.";
  } catch (e) {
    error.value = e.message;
  } finally {
    cargando.value = false;
  }
}

async function cambiarEstado(alerta) {
  cargando.value = true;
  mensaje.value = "";
  error.value = "";
  try {
    const datos = await api(`/alertas/${alerta.id}`, {
      metodo: "PUT",
      cuerpo: { activa: !alerta.activa },
    });
    alerta.activa = datos.alerta.activa;
    mensaje.value = datos.alerta.activa ? "Alerta activada." : "Alerta pausada.";
  } catch (e) {
    error.value = e.message;
  } finally {
    cargando.value = false;
  }
}

async function eliminar(alerta) {
  if (!window.confirm("¿Desea eliminar lógicamente esta alerta?")) return;
  cargando.value = true;
  mensaje.value = "";
  error.value = "";
  try {
    const datos = await api(`/alertas/${alerta.id}`, { metodo: "DELETE" });
    alerta.activa = false;
    mensaje.value = datos.mensaje;
  } catch (e) {
    error.value = e.message;
  } finally {
    cargando.value = false;
  }
}

onMounted(cargar);
</script>

<template>
  <div class="col-xl-10">
    <h1 class="h3 mb-3">Alertas de salud</h1>
    <p class="text-muted">
      Configure umbrales sobre sus métricas más recientes. El correo al profesional solo se envía
      cuando existe consentimiento vigente en el módulo de consultas.
    </p>

    <div v-if="mensaje" class="alert alert-success py-2">{{ mensaje }}</div>
    <div v-if="error" class="alert alert-danger py-2">{{ error }}</div>

    <div class="card mb-4">
      <div class="card-body">
        <h2 class="h5">Nueva alerta</h2>
        <form @submit.prevent="crear">
          <div class="row g-3">
            <div class="col-md-4">
              <label class="form-label" for="metrica">Métrica</label>
              <select id="metrica" v-model="formulario.metrica" class="form-select">
                <option v-for="metrica in metricas" :key="metrica.valor" :value="metrica.valor">
                  {{ metrica.etiqueta }}
                </option>
              </select>
            </div>
            <div class="col-md-4">
              <label class="form-label" for="operador">Condición</label>
              <select id="operador" v-model="formulario.operador" class="form-select">
                <option value="mayor">Mayor que</option>
                <option value="menor">Menor que</option>
              </select>
            </div>
            <div class="col-md-4">
              <label class="form-label" for="umbral">Umbral</label>
              <input
                id="umbral"
                v-model="formulario.umbral"
                class="form-control"
                type="number"
                step="any"
                required
              />
            </div>
          </div>

          <div class="form-check mt-3">
            <input
              id="notificarProfesional"
              v-model="formulario.notificar_profesional"
              class="form-check-input"
              type="checkbox"
            />
            <label class="form-check-label" for="notificarProfesional">
              Notificar a un profesional de salud
            </label>
          </div>

          <div v-if="formulario.notificar_profesional" class="mt-3">
            <label class="form-label" for="profesionalId">ID del profesional</label>
            <input
              id="profesionalId"
              v-model="formulario.profesional_id"
              class="form-control"
              type="number"
              min="1"
              step="1"
              required
            />
            <div class="form-text">
              El envío requiere consentimiento vigente del paciente en el módulo de consultas.
            </div>
          </div>

          <button
            class="btn btn-dark mt-3"
            type="submit"
            :disabled="cargando || !formularioValido"
          >
            Crear alerta
          </button>
        </form>
      </div>
    </div>

    <section class="mb-4">
      <h2 class="h5">Alertas configuradas</h2>
      <p v-if="cargando && !alertas.length" class="text-muted">Cargando alertas…</p>
      <p v-else-if="!alertas.length" class="text-muted">No hay alertas configuradas.</p>
      <div v-for="alerta in alertas" :key="alerta.id" class="card mb-3">
        <div class="card-body">
          <div class="d-flex justify-content-between gap-3 align-items-start">
            <div>
              <strong>{{ nombreMetrica(alerta.metrica) }}</strong>
              <span class="ms-2 badge" :class="alerta.activa ? 'text-bg-success' : 'text-bg-secondary'">
                {{ alerta.activa ? "Activa" : "Pausada" }}
              </span>
              <div class="text-muted">
                {{ condicion(alerta) }} {{ alerta.umbral }}
              </div>
              <small v-if="alerta.notificar_profesional" class="text-muted">
                Profesional vinculado: {{ alerta.profesional_id }}
              </small>
            </div>
            <div class="d-flex gap-2 flex-wrap">
              <button
                class="btn btn-outline-dark btn-sm"
                type="button"
                :disabled="cargando"
                @click="cambiarEstado(alerta)"
              >
                {{ alerta.activa ? "Pausar" : "Activar" }}
              </button>
              <button
                class="btn btn-outline-danger btn-sm"
                type="button"
                :disabled="cargando"
                @click="eliminar(alerta)"
              >
                Eliminar
              </button>
            </div>
          </div>
        </div>
      </div>
    </section>

    <section>
      <h2 class="h5">Historial reciente</h2>
      <div class="table-responsive">
        <table class="table table-sm align-middle">
          <thead>
            <tr>
              <th>Métrica</th>
              <th>Valor registrado</th>
              <th>Fecha</th>
            </tr>
          </thead>
          <tbody>
            <tr v-if="!historial.length">
              <td class="text-muted" colspan="3">No hay disparos registrados.</td>
            </tr>
            <tr v-for="disparo in historial" :key="disparo.id">
              <td>{{ nombreMetrica(disparo.metrica) }}</td>
              <td>{{ disparo.valor }}</td>
              <td>{{ fechaLegible(disparo.disparada_en) }}</td>
            </tr>
          </tbody>
        </table>
      </div>
    </section>
  </div>
</template>
