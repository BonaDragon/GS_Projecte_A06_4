package com.asistencia.asistencia.model;

import java.time.LocalDate;

public class dispositiu {
    private Integer idDispositiu;
    private String ubicacio;
    private String descripcio;
    private LocalDate dataInstalacio;
    private Boolean actiu;

    public dispositiu() {
    }

    public dispositiu(Integer idDispositiu, String ubicacio, String descripcio, LocalDate dataInstalacio, Boolean actiu) {
        this.idDispositiu = idDispositiu;
        this.ubicacio = ubicacio;
        this.descripcio = descripcio;
        this.dataInstalacio = dataInstalacio;
        this.actiu = actiu;
    }

    public Integer getIdDispositiu() {
        return idDispositiu;
    }

    public void setIdDispositiu(Integer idDispositiu) {
        this.idDispositiu = idDispositiu;
    }

    public String getUbicacio() {
        return ubicacio;
    }

    public void setUbicacio(String ubicacio) {
        this.ubicacio = ubicacio;
    }

    public String getDescripcio() {
        return descripcio;
    }

    public void setDescripcio(String descripcio) {
        this.descripcio = descripcio;
    }

    public LocalDate getDataInstalacio() {
        return dataInstalacio;
    }

    public void setDataInstalacio(LocalDate dataInstalacio) {
        this.dataInstalacio = dataInstalacio;
    }

    public Boolean getActiu() {
        return actiu;
    }

    public void setActiu(Boolean actiu) {
        this.actiu = actiu;
    }

    @Override
    public String toString() {
        return "Dispositiu [idDispositiu=" + idDispositiu + ", ubicacio=" + ubicacio + ", descripcio=" + descripcio
                + ", dataInstalacio=" + dataInstalacio + ", actiu=" + actiu + "]";
    }
}