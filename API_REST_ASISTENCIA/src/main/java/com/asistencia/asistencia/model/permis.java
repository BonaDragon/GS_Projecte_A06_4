package com.asistencia.asistencia.model;

import java.time.LocalDateTime;

public class permis {
    private Integer idPermis;
    private String tipusUsuari;
    private Integer idDispositiu;
    private Boolean permès;
    private LocalDateTime dataCreacio;

    public permis() {
    }

    public permis(Integer idPermis, String tipusUsuari, Integer idDispositiu, Boolean permès, LocalDateTime dataCreacio) {
        this.idPermis = idPermis;
        this.tipusUsuari = tipusUsuari;
        this.idDispositiu = idDispositiu;
        this.permès = permès;
        this.dataCreacio = dataCreacio;
    }

    public Integer getIdPermis() {
        return idPermis;
    }

    public void setIdPermis(Integer idPermis) {
        this.idPermis = idPermis;
    }

    public String getTipusUsuari() {
        return tipusUsuari;
    }

    public void setTipusUsuari(String tipusUsuari) {
        this.tipusUsuari = tipusUsuari;
    }

    public Integer getIdDispositiu() {
        return idDispositiu;
    }

    public void setIdDispositiu(Integer idDispositiu) {
        this.idDispositiu = idDispositiu;
    }

    public Boolean getPermès() {
        return permès;
    }

    public void setPermès(Boolean permès) {
        this.permès = permès;
    }

    public LocalDateTime getDataCreacio() {
        return dataCreacio;
    }

    public void setDataCreacio(LocalDateTime dataCreacio) {
        this.dataCreacio = dataCreacio;
    }

    @Override
    public String toString() {
        return "Permis [idPermis=" + idPermis + ", tipusUsuari=" + tipusUsuari + ", idDispositiu=" + idDispositiu
                + ", permès=" + permès + ", dataCreacio=" + dataCreacio + "]";
    }
}