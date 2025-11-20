package com.asistencia.asistencia.model;

import java.time.LocalDate;

public class targeta {
    private Integer idTargeta;
    private Integer idUsuari;
    private String uidTargeta;
    private LocalDate dataActivacio;
    private LocalDate dataDesactivacio;
    private Boolean activa;

    public targeta() {
    }

    public targeta(Integer idTargeta, Integer idUsuari, String uidTargeta, LocalDate dataActivacio,
                   LocalDate dataDesactivacio, Boolean activa) {
        this.idTargeta = idTargeta;
        this.idUsuari = idUsuari;
        this.uidTargeta = uidTargeta;
        this.dataActivacio = dataActivacio;
        this.dataDesactivacio = dataDesactivacio;
        this.activa = activa;
    }

    public Integer getIdTargeta() {
        return idTargeta;
    }

    public void setIdTargeta(Integer idTargeta) {
        this.idTargeta = idTargeta;
    }

    public Integer getIdUsuari() {
        return idUsuari;
    }

    public void setIdUsuari(Integer idUsuari) {
        this.idUsuari = idUsuari;
    }

    public String getUidTargeta() {
        return uidTargeta;
    }

    public void setUidTargeta(String uidTargeta) {
        this.uidTargeta = uidTargeta;
    }

    public LocalDate getDataActivacio() {
        return dataActivacio;
    }

    public void setDataActivacio(LocalDate dataActivacio) {
        this.dataActivacio = dataActivacio;
    }

    public LocalDate getDataDesactivacio() {
        return dataDesactivacio;
    }

    public void setDataDesactivacio(LocalDate dataDesactivacio) {
        this.dataDesactivacio = dataDesactivacio;
    }

    public Boolean getActiva() {
        return activa;
    }

    public void setActiva(Boolean activa) {
        this.activa = activa;
    }

    @Override
    public String toString() {
        return "Targeta [idTargeta=" + idTargeta + ", idUsuari=" + idUsuari + ", uidTargeta=" + uidTargeta
                + ", dataActivacio=" + dataActivacio + ", dataDesactivacio=" + dataDesactivacio + ", activa=" + activa
                + "]";
    }
}
