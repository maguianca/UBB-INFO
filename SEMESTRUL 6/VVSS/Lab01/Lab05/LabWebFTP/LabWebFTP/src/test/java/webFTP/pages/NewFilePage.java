package webFTP.pages;

import net.serenitybdd.core.annotations.findby.FindBy;
import net.serenitybdd.core.pages.WebElementFacade;
import net.thucydides.core.pages.PageObject;

public class NewFilePage extends PageObject {

    @FindBy(name = "newNames[1]")
    private WebElementFacade fileNameInput;

    @FindBy(name = "text")
    private WebElementFacade fileContentTextArea;

    @FindBy(xpath = "//*[@id=\"NewFileForm\"]/a[2]/img")
    private WebElementFacade saveButton;

    public void enter_file_name(String name) {
        fileNameInput.type(name);
    }

    public void enter_file_content(String content) {
        if (fileContentTextArea.isPresent()) {
            fileContentTextArea.type(content);
        }
    }

    public void click_save() {
        saveButton.click();
    }
}
