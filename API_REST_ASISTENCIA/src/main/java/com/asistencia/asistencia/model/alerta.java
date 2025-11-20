package com.asistencia.asistencia.model;

import java.time.LocalDate;
import java.time.LocalDateTime;

public class alerta {
    private Integer idAlerta;
    private Integer idFalta;
    private String tipusAlerta;
    private Double percentatgeFaltes;
    private LocalDate dataAlerta;
    private Boolean llegida;
    private LocalDateTime dataCreacio;

    public alerta() {
    }

    public alerta(Integer idAlerta, Integer idFalta, String tipusAlerta, Double percentatgeFaltes,
                  LocalDate dataAlerta, Boolean llegida, LocalDateTime dataCreacio) {
        this.idAlerta = idAlerta;
        this.idFalta = idFalta;
        this.tipusAlerta = tipusAlerta;
        this.percentatgeFaltes = percentatgeFaltes;
        this.dataAlerta = dataAlerta;
        this.llegida = llegida;
        this.dataCreacio = dataCreacio;
    }

    public Integer getIdAlerta() {
        return idAlerta;
    }

    public void setIdAlerta(Integer idAlerta) {
        this.idAlerta = idAlerta;
    }

    public Integer getIdFalta() {
        return idFalta;
    }

    public void setIdFalta(Integer idFalta) {
        this.idFalta = idFalta;
    }

    public String getTipusAlerta() {
        return tipusAlerta;
    }

    public void setTipusAlerta(String tipusAlerta) {
        this.tipusAlerta = tipusAlerta;
    }

    public Double getPercentatgeFaltes() {
        return percentatgeFaltes;
    }

    public void setPercentatgeFaltes(Double percentatgeFaltes) {
        this.percentatgeFaltes = percentatgeFaltes;
    }

    public LocalDate getDataAlerta() {
        return dataAlerta;
    }

    public void setDataAlerta(LocalDate dataAlerta) {
        this.dataAlerta = dataAlerta;
    }

    public Boolean getLlegida() {
        return llegida;
    }

    public void setLlegida(Boolean llegida) {
        this.llegida = llegida;
    }

    public LocalDateTime getDataCreacio() {
        return dataCreacio;
    }

    public void setDataCreacio(LocalDateTime dataCreacio) {
        this.dataCreacio = dataCreacio;
    }

    @Override
    public String toString() {
        return "Alerta [idAlerta=" + idAlerta + ", idFalta=" + idFalta + ", tipusAlerta=" + tipusAlerta
                + ", percentatgeFaltes=" + percentatgeFaltes + ", dataAlerta=" + dataAlerta + ", llegida=" + llegida
                + ", dataCreacio=" + dataCreacio + "]";
    }
}