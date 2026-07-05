#pragma once
#include <windows.h>
#include "../library/FormsStatus.h"
#include "../AuthManager.h"
#include "../TripManager.h"
#include "../../include/Stack.h"
#include <msclr/marshal_cppstd.h>

class AuthManager;
class TripManager;
class FileManager;


namespace LYNX {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Windows::Forms;
	using namespace System::Data;
	using namespace System::Drawing;

	public ref class PassengerMenuForm : public System::Windows::Forms::Form
	{
	public:
		PassengerMenuForm(void)
		{
			InitializeComponent();
			ConfigureForm();
		}

		PassengerMenuForm(AuthManager* auth, TripManager* trips, String^ passengerDni, FileManager* file)
		{
			this->authManager = auth;
			this->tripManager = trips;
			this->fileManager = file;
			this->loggedPassengerDni = passengerDni;

			InitializeComponent();
			ConfigureForm();
			// COMBOS BOX
			LoadCityCombos();
			
		}

	protected:
		~PassengerMenuForm()
		{
			if (components) delete components;
		}

		// OBJETOS
	private:
		AuthManager* authManager = nullptr;
		TripManager* tripManager = nullptr;
		FileManager* fileManager = nullptr;

		String^ loggedPassengerDni = "";

		// COMPONENTES
	private: System::Windows::Forms::Label^ ActualTripTitle;
	private: System::Windows::Forms::Panel^ vehiclePanel;
	private: System::Windows::Forms::Panel^ manualPanel;
	private: System::Windows::Forms::Panel^ topPanel;
	private: System::Windows::Forms::Button^ statusButton;
	private: System::Windows::Forms::Label^ onlineChip;
	private: System::Windows::Forms::Label^ topTitle;
	private: System::Windows::Forms::Panel^ profilePanel;
	private: System::Windows::Forms::Panel^ queuePanel;
	private: System::Windows::Forms::Label^ RequestTripTitle;
	private: System::Windows::Forms::Label^ ProfileTitle;
	private: System::Windows::Forms::Label^ HistoryTitle;
	private: System::Windows::Forms::TextBox^ tbDistance;
	private: System::Windows::Forms::Label^ lblDestination;
	private: System::Windows::Forms::Label^ lblOrigin;
	private: System::Windows::Forms::Button^ btnPremium;
	private: System::Windows::Forms::Button^ btnStandard;
	private: System::Windows::Forms::Button^ btnEconomic;
	private: System::Windows::Forms::Button^ btnSearch;
	private: System::Windows::Forms::Label^ lblTripType;
	private: System::Windows::Forms::Label^ lblDistance;
	private: System::Windows::Forms::Label^ lblTrips;
	private: System::Windows::Forms::Label^ lblName;
	private: System::Windows::Forms::Button^ btnUpdate;
	private: System::Windows::Forms::Label^ lblNumSpent;
	private: System::Windows::Forms::Label^ lblNumTrips;
	private: System::Windows::Forms::Label^ lblSpent;
	private: System::Windows::Forms::Label^ lblID;
	private: System::Windows::Forms::Label^ lblRating;
	private: System::Windows::Forms::Label^ lblDni;
	private: System::Windows::Forms::Label^ label8;
	private: System::Windows::Forms::Label^ lblUpdateProfile;
	private: System::Windows::Forms::TextBox^ tbNewPassword;
	private: System::Windows::Forms::TextBox^ tbNewName;
	private: System::Windows::Forms::TextBox^ tbPastPassword;
	private: System::Windows::Forms::Label^ lblPastPassword;
	private: System::Windows::Forms::Label^ lblNewPassword;
	private: System::Windows::Forms::Label^ lblNewName;
	private: System::Windows::Forms::Button^ btnConfirm;
	private: System::Windows::Forms::Label^ lblDriverDni;
	private: System::Windows::Forms::Label^ lblDriverName;
	private: System::Windows::Forms::Label^ lblFoundDriver;
	private: System::Windows::Forms::Button^ btnDecline;
	private: System::Windows::Forms::Button^ btnAccept;
	private: System::Windows::Forms::Label^ lblNoTrip;
	private: System::Windows::Forms::Label^ lblTypeTripText;
	private: System::Windows::Forms::Label^ lblTypeTrip;
	private: System::Windows::Forms::Label^ lblPriceNum;
	private: System::Windows::Forms::Label^ lblPrice;
	private: System::Windows::Forms::Label^ lblOriginDestination;
	private: System::Windows::Forms::FlowLayoutPanel^ flowLayoutPnlHistorialDeViajes;
	private: System::Windows::Forms::PictureBox^ pictureBoxIcon;
	private: System::Windows::Forms::Label^ lblLYNX;
	private: System::Windows::Forms::Panel^ pnlTopBar;
	private: System::Windows::Forms::Label^ label1;
	private: System::Windows::Forms::Label^ label2;
	private: System::Windows::Forms::Label^ label3;
	private: System::Windows::Forms::ComboBox^ cbOrigin;
	private: System::Windows::Forms::ComboBox^ cbDestination;
	private: System::ComponentModel::Container^ components;

		// WINDOWS INITIALIZE
	private:
	#pragma region Windows Form Designer generated code
		void InitializeComponent(void)
		{
			this->ActualTripTitle = (gcnew System::Windows::Forms::Label());
			this->vehiclePanel = (gcnew System::Windows::Forms::Panel());
			this->tbPastPassword = (gcnew System::Windows::Forms::TextBox());
			this->lblPastPassword = (gcnew System::Windows::Forms::Label());
			this->lblUpdateProfile = (gcnew System::Windows::Forms::Label());
			this->lblRating = (gcnew System::Windows::Forms::Label());
			this->lblDni = (gcnew System::Windows::Forms::Label());
			this->label8 = (gcnew System::Windows::Forms::Label());
			this->lblNumSpent = (gcnew System::Windows::Forms::Label());
			this->lblNumTrips = (gcnew System::Windows::Forms::Label());
			this->lblSpent = (gcnew System::Windows::Forms::Label());
			this->lblID = (gcnew System::Windows::Forms::Label());
			this->lblTrips = (gcnew System::Windows::Forms::Label());
			this->lblName = (gcnew System::Windows::Forms::Label());
			this->btnUpdate = (gcnew System::Windows::Forms::Button());
			this->ProfileTitle = (gcnew System::Windows::Forms::Label());
			this->tbNewName = (gcnew System::Windows::Forms::TextBox());
			this->lblNewName = (gcnew System::Windows::Forms::Label());
			this->lblNewPassword = (gcnew System::Windows::Forms::Label());
			this->tbNewPassword = (gcnew System::Windows::Forms::TextBox());
			this->btnConfirm = (gcnew System::Windows::Forms::Button());
			this->manualPanel = (gcnew System::Windows::Forms::Panel());
			this->flowLayoutPnlHistorialDeViajes = (gcnew System::Windows::Forms::FlowLayoutPanel());
			this->HistoryTitle = (gcnew System::Windows::Forms::Label());
			this->topPanel = (gcnew System::Windows::Forms::Panel());
			this->statusButton = (gcnew System::Windows::Forms::Button());
			this->onlineChip = (gcnew System::Windows::Forms::Label());
			this->topTitle = (gcnew System::Windows::Forms::Label());
			this->profilePanel = (gcnew System::Windows::Forms::Panel());
			this->cbDestination = (gcnew System::Windows::Forms::ComboBox());
			this->cbOrigin = (gcnew System::Windows::Forms::ComboBox());
			this->lblTripType = (gcnew System::Windows::Forms::Label());
			this->lblDistance = (gcnew System::Windows::Forms::Label());
			this->btnPremium = (gcnew System::Windows::Forms::Button());
			this->btnStandard = (gcnew System::Windows::Forms::Button());
			this->btnEconomic = (gcnew System::Windows::Forms::Button());
			this->btnSearch = (gcnew System::Windows::Forms::Button());
			this->tbDistance = (gcnew System::Windows::Forms::TextBox());
			this->lblDestination = (gcnew System::Windows::Forms::Label());
			this->lblOrigin = (gcnew System::Windows::Forms::Label());
			this->RequestTripTitle = (gcnew System::Windows::Forms::Label());
			this->queuePanel = (gcnew System::Windows::Forms::Panel());
			this->lblTypeTripText = (gcnew System::Windows::Forms::Label());
			this->lblTypeTrip = (gcnew System::Windows::Forms::Label());
			this->lblPriceNum = (gcnew System::Windows::Forms::Label());
			this->lblPrice = (gcnew System::Windows::Forms::Label());
			this->lblOriginDestination = (gcnew System::Windows::Forms::Label());
			this->lblNoTrip = (gcnew System::Windows::Forms::Label());
			this->btnDecline = (gcnew System::Windows::Forms::Button());
			this->btnAccept = (gcnew System::Windows::Forms::Button());
			this->lblDriverDni = (gcnew System::Windows::Forms::Label());
			this->lblDriverName = (gcnew System::Windows::Forms::Label());
			this->lblFoundDriver = (gcnew System::Windows::Forms::Label());
			this->pictureBoxIcon = (gcnew System::Windows::Forms::PictureBox());
			this->lblLYNX = (gcnew System::Windows::Forms::Label());
			this->pnlTopBar = (gcnew System::Windows::Forms::Panel());
			this->label1 = (gcnew System::Windows::Forms::Label());
			this->label2 = (gcnew System::Windows::Forms::Label());
			this->label3 = (gcnew System::Windows::Forms::Label());
			this->vehiclePanel->SuspendLayout();
			this->manualPanel->SuspendLayout();
			this->topPanel->SuspendLayout();
			this->profilePanel->SuspendLayout();
			this->queuePanel->SuspendLayout();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->pictureBoxIcon))->BeginInit();
			this->pnlTopBar->SuspendLayout();
			this->SuspendLayout();
			// 
			// ActualTripTitle
			// 
			this->ActualTripTitle->Font = (gcnew System::Drawing::Font(L"Bahnschrift", 20, System::Drawing::FontStyle::Bold));
			this->ActualTripTitle->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(28)), static_cast<System::Int32>(static_cast<System::Byte>(33)),
				static_cast<System::Int32>(static_cast<System::Byte>(39)));
			this->ActualTripTitle->Location = System::Drawing::Point(9, 8);
			this->ActualTripTitle->Name = L"ActualTripTitle";
			this->ActualTripTitle->Size = System::Drawing::Size(220, 52);
			this->ActualTripTitle->TabIndex = 0;
			this->ActualTripTitle->Text = L"Viaje Actual";
			// 
			// vehiclePanel
			// 
			this->vehiclePanel->Anchor = static_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Right));
			this->vehiclePanel->BackColor = System::Drawing::Color::White;
			this->vehiclePanel->Controls->Add(this->tbPastPassword);
			this->vehiclePanel->Controls->Add(this->lblPastPassword);
			this->vehiclePanel->Controls->Add(this->lblRating);
			this->vehiclePanel->Controls->Add(this->lblDni);
			this->vehiclePanel->Controls->Add(this->label8);
			this->vehiclePanel->Controls->Add(this->lblNumSpent);
			this->vehiclePanel->Controls->Add(this->lblNumTrips);
			this->vehiclePanel->Controls->Add(this->lblSpent);
			this->vehiclePanel->Controls->Add(this->lblID);
			this->vehiclePanel->Controls->Add(this->lblTrips);
			this->vehiclePanel->Controls->Add(this->lblName);
			this->vehiclePanel->Controls->Add(this->btnUpdate);
			this->vehiclePanel->Controls->Add(this->tbNewName);
			this->vehiclePanel->Controls->Add(this->lblNewName);
			this->vehiclePanel->Controls->Add(this->lblNewPassword);
			this->vehiclePanel->Controls->Add(this->tbNewPassword);
			this->vehiclePanel->Controls->Add(this->btnConfirm);
			this->vehiclePanel->Controls->Add(this->lblUpdateProfile);
			this->vehiclePanel->Controls->Add(this->ProfileTitle);
			this->vehiclePanel->Location = System::Drawing::Point(1074, 209);
			this->vehiclePanel->Name = L"vehiclePanel";
			this->vehiclePanel->Size = System::Drawing::Size(406, 387);
			this->vehiclePanel->TabIndex = 9;
			// 
			// tbPastPassword
			// 
			this->tbPastPassword->Anchor = static_cast<System::Windows::Forms::AnchorStyles>(((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Left)
				| System::Windows::Forms::AnchorStyles::Right));
			this->tbPastPassword->Font = (gcnew System::Drawing::Font(L"Bahnschrift", 12));
			this->tbPastPassword->Location = System::Drawing::Point(14, 186);
			this->tbPastPassword->Name = L"tbPastPassword";
			this->tbPastPassword->PasswordChar = '*';
			this->tbPastPassword->Size = System::Drawing::Size(379, 27);
			this->tbPastPassword->TabIndex = 38;
			this->tbPastPassword->Visible = false;
			// 
			// lblPastPassword
			// 
			this->lblPastPassword->AutoSize = true;
			this->lblPastPassword->Font = (gcnew System::Drawing::Font(L"Bahnschrift", 10, System::Drawing::FontStyle::Bold));
			this->lblPastPassword->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(28)), static_cast<System::Int32>(static_cast<System::Byte>(33)),
				static_cast<System::Int32>(static_cast<System::Byte>(39)));
			this->lblPastPassword->Location = System::Drawing::Point(12, 162);
			this->lblPastPassword->Name = L"lblPastPassword";
			this->lblPastPassword->Size = System::Drawing::Size(126, 17);
			this->lblPastPassword->TabIndex = 37;
			this->lblPastPassword->Text = L"Contrasena Previa";
			this->lblPastPassword->Visible = false;
			// 
			// lblUpdateProfile
			// 
			this->lblUpdateProfile->Font = (gcnew System::Drawing::Font(L"Bahnschrift", 20, System::Drawing::FontStyle::Bold));
			this->lblUpdateProfile->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(28)), static_cast<System::Int32>(static_cast<System::Byte>(33)),
				static_cast<System::Int32>(static_cast<System::Byte>(39)));
			this->lblUpdateProfile->Location = System::Drawing::Point(11, 4);
			this->lblUpdateProfile->Name = L"lblUpdateProfile";
			this->lblUpdateProfile->Size = System::Drawing::Size(220, 41);
			this->lblUpdateProfile->TabIndex = 27;
			this->lblUpdateProfile->Text = L"Actualizar Perfil";
			this->lblUpdateProfile->Visible = false;
			// 
			// lblRating
			// 
			this->lblRating->Anchor = static_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Right));
			this->lblRating->AutoSize = true;
			this->lblRating->Font = (gcnew System::Drawing::Font(L"Bahnschrift", 20, System::Drawing::FontStyle::Bold));
			this->lblRating->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(28)), static_cast<System::Int32>(static_cast<System::Byte>(33)),
				static_cast<System::Int32>(static_cast<System::Byte>(39)));
			this->lblRating->Location = System::Drawing::Point(343, 4);
			this->lblRating->Name = L"lblRating";
			this->lblRating->Size = System::Drawing::Size(50, 33);
			this->lblRating->TabIndex = 35;
			this->lblRating->Text = L"5.0";
			// 
			// lblDni
			// 
			this->lblDni->AutoSize = true;
			this->lblDni->Font = (gcnew System::Drawing::Font(L"Bahnschrift", 13, System::Drawing::FontStyle::Bold));
			this->lblDni->ForeColor = System::Drawing::SystemColors::ControlDark;
			this->lblDni->Location = System::Drawing::Point(11, 89);
			this->lblDni->Name = L"lblDni";
			this->lblDni->Size = System::Drawing::Size(40, 22);
			this->lblDni->TabIndex = 34;
			this->lblDni->Text = L"DNI";
			// 
			// label8
			// 
			this->label8->AutoSize = true;
			this->label8->Font = (gcnew System::Drawing::Font(L"Bahnschrift", 20, System::Drawing::FontStyle::Bold));
			this->label8->ForeColor = System::Drawing::SystemColors::ActiveCaptionText;
			this->label8->Location = System::Drawing::Point(12, 88);
			this->label8->Name = L"label8";
			this->label8->Size = System::Drawing::Size(0, 33);
			this->label8->TabIndex = 33;
			// 
			// lblNumSpent
			// 
			this->lblNumSpent->Font = (gcnew System::Drawing::Font(L"Bahnschrift", 20, System::Drawing::FontStyle::Bold));
			this->lblNumSpent->ForeColor = System::Drawing::SystemColors::ActiveCaptionText;
			this->lblNumSpent->Location = System::Drawing::Point(243, 184);
			this->lblNumSpent->Name = L"lblNumSpent";
			this->lblNumSpent->Size = System::Drawing::Size(151, 33);
			this->lblNumSpent->TabIndex = 32;
			this->lblNumSpent->Text = L"S/.0";
			// 
			// lblNumTrips
			// 
			this->lblNumTrips->AutoSize = true;
			this->lblNumTrips->Font = (gcnew System::Drawing::Font(L"Bahnschrift", 20, System::Drawing::FontStyle::Bold));
			this->lblNumTrips->ForeColor = System::Drawing::SystemColors::ActiveCaptionText;
			this->lblNumTrips->Location = System::Drawing::Point(87, 183);
			this->lblNumTrips->Name = L"lblNumTrips";
			this->lblNumTrips->Size = System::Drawing::Size(30, 33);
			this->lblNumTrips->TabIndex = 31;
			this->lblNumTrips->Text = L"0";
			// 
			// lblSpent
			// 
			this->lblSpent->AutoSize = true;
			this->lblSpent->Font = (gcnew System::Drawing::Font(L"Bahnschrift", 20, System::Drawing::FontStyle::Bold));
			this->lblSpent->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(28)), static_cast<System::Int32>(static_cast<System::Byte>(33)),
				static_cast<System::Int32>(static_cast<System::Byte>(39)));
			this->lblSpent->Location = System::Drawing::Point(247, 150);
			this->lblSpent->Name = L"lblSpent";
			this->lblSpent->Size = System::Drawing::Size(113, 33);
			this->lblSpent->TabIndex = 30;
			this->lblSpent->Text = L"Gastado";
			// 
			// lblID
			// 
			this->lblID->AutoSize = true;
			this->lblID->Font = (gcnew System::Drawing::Font(L"Bahnschrift", 10, System::Drawing::FontStyle::Bold));
			this->lblID->ForeColor = System::Drawing::SystemColors::ControlDark;
			this->lblID->Location = System::Drawing::Point(12, 43);
			this->lblID->Name = L"lblID";
			this->lblID->Size = System::Drawing::Size(21, 17);
			this->lblID->TabIndex = 29;
			this->lblID->Text = L"ID";
			// 
			// lblTrips
			// 
			this->lblTrips->AutoSize = true;
			this->lblTrips->Font = (gcnew System::Drawing::Font(L"Bahnschrift", 20, System::Drawing::FontStyle::Bold));
			this->lblTrips->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(28)), static_cast<System::Int32>(static_cast<System::Byte>(33)),
				static_cast<System::Int32>(static_cast<System::Byte>(39)));
			this->lblTrips->Location = System::Drawing::Point(60, 150);
			this->lblTrips->Name = L"lblTrips";
			this->lblTrips->Size = System::Drawing::Size(87, 33);
			this->lblTrips->TabIndex = 28;
			this->lblTrips->Text = L"Viajes";
			// 
			// lblName
			// 
			this->lblName->AutoSize = true;
			this->lblName->Font = (gcnew System::Drawing::Font(L"Bahnschrift", 20, System::Drawing::FontStyle::Bold));
			this->lblName->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(28)), static_cast<System::Int32>(static_cast<System::Byte>(33)),
				static_cast<System::Int32>(static_cast<System::Byte>(39)));
			this->lblName->Location = System::Drawing::Point(8, 56);
			this->lblName->Name = L"lblName";
			this->lblName->Size = System::Drawing::Size(113, 33);
			this->lblName->TabIndex = 27;
			this->lblName->Text = L"Nombre";
			// 
			// btnUpdate
			// 
			this->btnUpdate->Anchor = static_cast<System::Windows::Forms::AnchorStyles>(((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Left)
				| System::Windows::Forms::AnchorStyles::Right));
			this->btnUpdate->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(28)), static_cast<System::Int32>(static_cast<System::Byte>(33)),
				static_cast<System::Int32>(static_cast<System::Byte>(39)));
			this->btnUpdate->FlatStyle = System::Windows::Forms::FlatStyle::Popup;
			this->btnUpdate->Font = (gcnew System::Drawing::Font(L"Bahnschrift", 20, System::Drawing::FontStyle::Bold));
			this->btnUpdate->ForeColor = System::Drawing::SystemColors::ButtonHighlight;
			this->btnUpdate->Location = System::Drawing::Point(134, 275);
			this->btnUpdate->Name = L"btnUpdate";
			this->btnUpdate->Size = System::Drawing::Size(154, 44);
			this->btnUpdate->TabIndex = 27;
			this->btnUpdate->Text = L"Actualizar";
			this->btnUpdate->UseVisualStyleBackColor = false;
			this->btnUpdate->Click += gcnew System::EventHandler(this, &PassengerMenuForm::btnUpdate_Click);
			this->btnUpdate->MouseEnter += gcnew System::EventHandler(this, &PassengerMenuForm::btnUpdate_MouseEnter);
			this->btnUpdate->MouseLeave += gcnew System::EventHandler(this, &PassengerMenuForm::btnUpdate_MouseLeave);
			// 
			// ProfileTitle
			// 
			this->ProfileTitle->Font = (gcnew System::Drawing::Font(L"Bahnschrift", 20, System::Drawing::FontStyle::Bold));
			this->ProfileTitle->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(24)), static_cast<System::Int32>(static_cast<System::Byte>(27)),
				static_cast<System::Int32>(static_cast<System::Byte>(31)));
			this->ProfileTitle->Location = System::Drawing::Point(9, 7);
			this->ProfileTitle->Name = L"ProfileTitle";
			this->ProfileTitle->Size = System::Drawing::Size(220, 28);
			this->ProfileTitle->TabIndex = 6;
			this->ProfileTitle->Text = L"Perfil";
			// 
			// tbNewName
			// 
			this->tbNewName->Anchor = static_cast<System::Windows::Forms::AnchorStyles>(((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Left)
				| System::Windows::Forms::AnchorStyles::Right));
			this->tbNewName->Font = (gcnew System::Drawing::Font(L"Bahnschrift", 12));
			this->tbNewName->Location = System::Drawing::Point(14, 65);
			this->tbNewName->Name = L"tbNewName";
			this->tbNewName->Size = System::Drawing::Size(379, 27);
			this->tbNewName->TabIndex = 27;
			this->tbNewName->Visible = false;
			// 
			// lblNewName
			// 
			this->lblNewName->AutoSize = true;
			this->lblNewName->Font = (gcnew System::Drawing::Font(L"Bahnschrift", 10, System::Drawing::FontStyle::Bold));
			this->lblNewName->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(28)), static_cast<System::Int32>(static_cast<System::Byte>(33)),
				static_cast<System::Int32>(static_cast<System::Byte>(39)));
			this->lblNewName->Location = System::Drawing::Point(12, 45);
			this->lblNewName->Name = L"lblNewName";
			this->lblNewName->Size = System::Drawing::Size(105, 17);
			this->lblNewName->TabIndex = 27;
			this->lblNewName->Text = L"Nuevo Nombre";
			this->lblNewName->Visible = false;
			// 
			// lblNewPassword
			// 
			this->lblNewPassword->AutoSize = true;
			this->lblNewPassword->Font = (gcnew System::Drawing::Font(L"Bahnschrift", 10, System::Drawing::FontStyle::Bold));
			this->lblNewPassword->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(28)), static_cast<System::Int32>(static_cast<System::Byte>(33)),
				static_cast<System::Int32>(static_cast<System::Byte>(39)));
			this->lblNewPassword->Location = System::Drawing::Point(13, 102);
			this->lblNewPassword->Name = L"lblNewPassword";
			this->lblNewPassword->Size = System::Drawing::Size(125, 17);
			this->lblNewPassword->TabIndex = 27;
			this->lblNewPassword->Text = L"Nueva Contrasena";
			this->lblNewPassword->Visible = false;
			// 
			// tbNewPassword
			// 
			this->tbNewPassword->Anchor = static_cast<System::Windows::Forms::AnchorStyles>(((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Left)
				| System::Windows::Forms::AnchorStyles::Right));
			this->tbNewPassword->Font = (gcnew System::Drawing::Font(L"Bahnschrift", 12));
			this->tbNewPassword->Location = System::Drawing::Point(14, 124);
			this->tbNewPassword->Name = L"tbNewPassword";
			this->tbNewPassword->PasswordChar = '*';
			this->tbNewPassword->Size = System::Drawing::Size(379, 27);
			this->tbNewPassword->TabIndex = 36;
			this->tbNewPassword->Visible = false;
			// 
			// btnConfirm
			// 
			this->btnConfirm->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(28)), static_cast<System::Int32>(static_cast<System::Byte>(33)),
				static_cast<System::Int32>(static_cast<System::Byte>(39)));
			this->btnConfirm->FlatStyle = System::Windows::Forms::FlatStyle::Popup;
			this->btnConfirm->Font = (gcnew System::Drawing::Font(L"Bahnschrift", 20, System::Drawing::FontStyle::Bold));
			this->btnConfirm->ForeColor = System::Drawing::SystemColors::ButtonHighlight;
			this->btnConfirm->Location = System::Drawing::Point(135, 275);
			this->btnConfirm->Name = L"btnConfirm";
			this->btnConfirm->Size = System::Drawing::Size(154, 44);
			this->btnConfirm->TabIndex = 27;
			this->btnConfirm->Text = L"Confirmar";
			this->btnConfirm->TextAlign = System::Drawing::ContentAlignment::BottomCenter;
			this->btnConfirm->UseVisualStyleBackColor = false;
			this->btnConfirm->Visible = false;
			this->btnConfirm->Click += gcnew System::EventHandler(this, &PassengerMenuForm::btnConfirm_Click);
			// 
			// manualPanel
			// 
			this->manualPanel->Anchor = static_cast<System::Windows::Forms::AnchorStyles>((((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Bottom)
				| System::Windows::Forms::AnchorStyles::Left)
				| System::Windows::Forms::AnchorStyles::Right));
			this->manualPanel->BackColor = System::Drawing::Color::White;
			this->manualPanel->Controls->Add(this->flowLayoutPnlHistorialDeViajes);
			this->manualPanel->Controls->Add(this->HistoryTitle);
			this->manualPanel->Location = System::Drawing::Point(0, 614);
			this->manualPanel->Name = L"manualPanel";
			this->manualPanel->Size = System::Drawing::Size(1480, 308);
			this->manualPanel->TabIndex = 10;
			// 
			// flowLayoutPnlHistorialDeViajes
			// 
			this->flowLayoutPnlHistorialDeViajes->Anchor = static_cast<System::Windows::Forms::AnchorStyles>((((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Bottom)
				| System::Windows::Forms::AnchorStyles::Left)
				| System::Windows::Forms::AnchorStyles::Right));
			this->flowLayoutPnlHistorialDeViajes->AutoScroll = true;
			this->flowLayoutPnlHistorialDeViajes->Location = System::Drawing::Point(15, 43);
			this->flowLayoutPnlHistorialDeViajes->Name = L"flowLayoutPnlHistorialDeViajes";
			this->flowLayoutPnlHistorialDeViajes->Size = System::Drawing::Size(1453, 251);
			this->flowLayoutPnlHistorialDeViajes->TabIndex = 17;
			// 
			// HistoryTitle
			// 
			this->HistoryTitle->Font = (gcnew System::Drawing::Font(L"Bahnschrift", 18, System::Drawing::FontStyle::Bold));
			this->HistoryTitle->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(28)), static_cast<System::Int32>(static_cast<System::Byte>(33)),
				static_cast<System::Int32>(static_cast<System::Byte>(39)));
			this->HistoryTitle->Location = System::Drawing::Point(10, 12);
			this->HistoryTitle->Name = L"HistoryTitle";
			this->HistoryTitle->Size = System::Drawing::Size(220, 28);
			this->HistoryTitle->TabIndex = 17;
			this->HistoryTitle->Text = L"Historial de Viajes";
			// 
			// topPanel
			// 
			this->topPanel->Anchor = static_cast<System::Windows::Forms::AnchorStyles>(((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Left)
				| System::Windows::Forms::AnchorStyles::Right));
			this->topPanel->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(28)), static_cast<System::Int32>(static_cast<System::Byte>(33)),
				static_cast<System::Int32>(static_cast<System::Byte>(39)));
			this->topPanel->Controls->Add(this->statusButton);
			this->topPanel->Controls->Add(this->onlineChip);
			this->topPanel->Controls->Add(this->topTitle);
			this->topPanel->Location = System::Drawing::Point(0, 91);
			this->topPanel->Name = L"topPanel";
			this->topPanel->Size = System::Drawing::Size(1480, 103);
			this->topPanel->TabIndex = 6;
			// 
			// statusButton
			// 
			this->statusButton->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(199)), static_cast<System::Int32>(static_cast<System::Byte>(202)),
				static_cast<System::Int32>(static_cast<System::Byte>(133)));
			this->statusButton->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
			this->statusButton->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9, System::Drawing::FontStyle::Bold));
			this->statusButton->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(21)), static_cast<System::Int32>(static_cast<System::Byte>(25)),
				static_cast<System::Int32>(static_cast<System::Byte>(30)));
			this->statusButton->Location = System::Drawing::Point(1000, 102);
			this->statusButton->Name = L"statusButton";
			this->statusButton->Size = System::Drawing::Size(170, 40);
			this->statusButton->TabIndex = 3;
			this->statusButton->Text = L"Cambiar estado";
			this->statusButton->UseVisualStyleBackColor = false;
			// 
			// onlineChip
			// 
			this->onlineChip->Anchor = static_cast<System::Windows::Forms::AnchorStyles>(((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Left)
				| System::Windows::Forms::AnchorStyles::Right));
			this->onlineChip->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(38)), static_cast<System::Int32>(static_cast<System::Byte>(54)),
				static_cast<System::Int32>(static_cast<System::Byte>(43)));
			this->onlineChip->Font = (gcnew System::Drawing::Font(L"Segoe UI", 9, System::Drawing::FontStyle::Bold));
			this->onlineChip->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(194)), static_cast<System::Int32>(static_cast<System::Byte>(239)),
				static_cast<System::Int32>(static_cast<System::Byte>(113)));
			this->onlineChip->Location = System::Drawing::Point(1217, 32);
			this->onlineChip->Name = L"onlineChip";
			this->onlineChip->Size = System::Drawing::Size(244, 34);
			this->onlineChip->TabIndex = 2;
			this->onlineChip->Text = L"Online";
			this->onlineChip->TextAlign = System::Drawing::ContentAlignment::MiddleCenter;
			// 
			// topTitle
			// 
			this->topTitle->Font = (gcnew System::Drawing::Font(L"Bahnschrift", 30, System::Drawing::FontStyle::Bold));
			this->topTitle->ForeColor = System::Drawing::Color::White;
			this->topTitle->Location = System::Drawing::Point(11, 25);
			this->topTitle->Name = L"topTitle";
			this->topTitle->Size = System::Drawing::Size(1145, 52);
			this->topTitle->TabIndex = 0;
			this->topTitle->Text = L"Bienvenido";
			// 
			// profilePanel
			// 
			this->profilePanel->BackColor = System::Drawing::Color::White;
			this->profilePanel->Controls->Add(this->cbDestination);
			this->profilePanel->Controls->Add(this->cbOrigin);
			this->profilePanel->Controls->Add(this->lblTripType);
			this->profilePanel->Controls->Add(this->lblDistance);
			this->profilePanel->Controls->Add(this->btnPremium);
			this->profilePanel->Controls->Add(this->btnStandard);
			this->profilePanel->Controls->Add(this->btnEconomic);
			this->profilePanel->Controls->Add(this->btnSearch);
			this->profilePanel->Controls->Add(this->tbDistance);
			this->profilePanel->Controls->Add(this->lblDestination);
			this->profilePanel->Controls->Add(this->lblOrigin);
			this->profilePanel->Controls->Add(this->RequestTripTitle);
			this->profilePanel->Location = System::Drawing::Point(0, 209);
			this->profilePanel->Name = L"profilePanel";
			this->profilePanel->Size = System::Drawing::Size(426, 387);
			this->profilePanel->TabIndex = 7;
			// 
			// cbDestination
			// 
			this->cbDestination->Anchor = static_cast<System::Windows::Forms::AnchorStyles>(((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Bottom)
				| System::Windows::Forms::AnchorStyles::Left));
			this->cbDestination->AutoCompleteSource = System::Windows::Forms::AutoCompleteSource::ListItems;
			this->cbDestination->BackColor = System::Drawing::Color::WhiteSmoke;
			this->cbDestination->Cursor = System::Windows::Forms::Cursors::Hand;
			this->cbDestination->DropDownHeight = 120;
			this->cbDestination->DropDownWidth = 80;
			this->cbDestination->FlatStyle = System::Windows::Forms::FlatStyle::Popup;
			this->cbDestination->Font = (gcnew System::Drawing::Font(L"Bahnschrift SemiBold", 12, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->cbDestination->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(28)), static_cast<System::Int32>(static_cast<System::Byte>(33)),
				static_cast<System::Int32>(static_cast<System::Byte>(39)));
			this->cbDestination->FormattingEnabled = true;
			this->cbDestination->IntegralHeight = false;
			this->cbDestination->Location = System::Drawing::Point(235, 98);
			this->cbDestination->MaxDropDownItems = 6;
			this->cbDestination->MaxLength = 20;
			this->cbDestination->Name = L"cbDestination";
			this->cbDestination->Size = System::Drawing::Size(173, 27);
			this->cbDestination->Sorted = true;
			this->cbDestination->TabIndex = 29;
			this->cbDestination->Text = L"Ingresa Destino";
			this->cbDestination->SelectedIndexChanged += gcnew System::EventHandler(this, &PassengerMenuForm::RouteComboDestiny_Changed);
			this->cbDestination->TextChanged += gcnew System::EventHandler(this, &PassengerMenuForm::RouteComboDestiny_Changed);
			this->cbDestination->Leave += gcnew System::EventHandler(this, &PassengerMenuForm::cbDestination_Leave);
			// 
			// cbOrigin
			// 
			this->cbOrigin->Anchor = static_cast<System::Windows::Forms::AnchorStyles>(((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Bottom)
				| System::Windows::Forms::AnchorStyles::Left));
			this->cbOrigin->AutoCompleteSource = System::Windows::Forms::AutoCompleteSource::ListItems;
			this->cbOrigin->BackColor = System::Drawing::Color::WhiteSmoke;
			this->cbOrigin->Cursor = System::Windows::Forms::Cursors::Hand;
			this->cbOrigin->DropDownHeight = 120;
			this->cbOrigin->DropDownWidth = 80;
			this->cbOrigin->FlatStyle = System::Windows::Forms::FlatStyle::Popup;
			this->cbOrigin->Font = (gcnew System::Drawing::Font(L"Bahnschrift SemiBold", 12, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->cbOrigin->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(28)), static_cast<System::Int32>(static_cast<System::Byte>(33)),
				static_cast<System::Int32>(static_cast<System::Byte>(39)));
			this->cbOrigin->FormattingEnabled = true;
			this->cbOrigin->IntegralHeight = false;
			this->cbOrigin->Location = System::Drawing::Point(15, 98);
			this->cbOrigin->MaxDropDownItems = 6;
			this->cbOrigin->MaxLength = 20;
			this->cbOrigin->Name = L"cbOrigin";
			this->cbOrigin->Size = System::Drawing::Size(168, 27);
			this->cbOrigin->Sorted = true;
			this->cbOrigin->TabIndex = 27;
			this->cbOrigin->Text = L"Ingresa Origen";
			this->cbOrigin->SelectedIndexChanged += gcnew System::EventHandler(this, &PassengerMenuForm::RouteCombo_Changed);
			this->cbOrigin->TextChanged += gcnew System::EventHandler(this, &PassengerMenuForm::RouteCombo_Changed);
			this->cbOrigin->Leave += gcnew System::EventHandler(this, &PassengerMenuForm::cbOrigin_Leave);
			// 
			// lblTripType
			// 
			this->lblTripType->Anchor = static_cast<System::Windows::Forms::AnchorStyles>(((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Bottom)
				| System::Windows::Forms::AnchorStyles::Left));
			this->lblTripType->AutoSize = true;
			this->lblTripType->Font = (gcnew System::Drawing::Font(L"Bahnschrift", 10, System::Drawing::FontStyle::Bold));
			this->lblTripType->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(28)), static_cast<System::Int32>(static_cast<System::Byte>(33)),
				static_cast<System::Int32>(static_cast<System::Byte>(39)));
			this->lblTripType->Location = System::Drawing::Point(163, 164);
			this->lblTripType->Name = L"lblTripType";
			this->lblTripType->Size = System::Drawing::Size(90, 17);
			this->lblTripType->TabIndex = 26;
			this->lblTripType->Text = L"Tipo de Viaje";
			// 
			// lblDistance
			// 
			this->lblDistance->Anchor = static_cast<System::Windows::Forms::AnchorStyles>(((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Bottom)
				| System::Windows::Forms::AnchorStyles::Left));
			this->lblDistance->AutoSize = true;
			this->lblDistance->Font = (gcnew System::Drawing::Font(L"Bahnschrift", 10, System::Drawing::FontStyle::Bold));
			this->lblDistance->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(28)), static_cast<System::Int32>(static_cast<System::Byte>(33)),
				static_cast<System::Int32>(static_cast<System::Byte>(39)));
			this->lblDistance->Location = System::Drawing::Point(16, 163);
			this->lblDistance->Name = L"lblDistance";
			this->lblDistance->Size = System::Drawing::Size(99, 17);
			this->lblDistance->TabIndex = 25;
			this->lblDistance->Text = L"Distancia (km)";
			// 
			// btnPremium
			// 
			this->btnPremium->Anchor = static_cast<System::Windows::Forms::AnchorStyles>(((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Bottom)
				| System::Windows::Forms::AnchorStyles::Left));
			this->btnPremium->BackColor = System::Drawing::Color::White;
			this->btnPremium->FlatStyle = System::Windows::Forms::FlatStyle::Popup;
			this->btnPremium->Font = (gcnew System::Drawing::Font(L"Bahnschrift", 8, System::Drawing::FontStyle::Bold));
			this->btnPremium->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(28)), static_cast<System::Int32>(static_cast<System::Byte>(33)),
				static_cast<System::Int32>(static_cast<System::Byte>(39)));
			this->btnPremium->Location = System::Drawing::Point(333, 183);
			this->btnPremium->Name = L"btnPremium";
			this->btnPremium->Size = System::Drawing::Size(75, 33);
			this->btnPremium->TabIndex = 24;
			this->btnPremium->Text = L"Premium";
			this->btnPremium->UseVisualStyleBackColor = false;
			this->btnPremium->Click += gcnew System::EventHandler(this, &PassengerMenuForm::btnPremium_Click);
			// 
			// btnStandard
			// 
			this->btnStandard->Anchor = static_cast<System::Windows::Forms::AnchorStyles>(((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Bottom)
				| System::Windows::Forms::AnchorStyles::Left));
			this->btnStandard->BackColor = System::Drawing::Color::White;
			this->btnStandard->FlatStyle = System::Windows::Forms::FlatStyle::Popup;
			this->btnStandard->Font = (gcnew System::Drawing::Font(L"Bahnschrift", 8, System::Drawing::FontStyle::Bold));
			this->btnStandard->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(28)), static_cast<System::Int32>(static_cast<System::Byte>(33)),
				static_cast<System::Int32>(static_cast<System::Byte>(39)));
			this->btnStandard->Location = System::Drawing::Point(249, 183);
			this->btnStandard->Name = L"btnStandard";
			this->btnStandard->Size = System::Drawing::Size(75, 33);
			this->btnStandard->TabIndex = 23;
			this->btnStandard->Text = L"Standard";
			this->btnStandard->UseVisualStyleBackColor = false;
			this->btnStandard->Click += gcnew System::EventHandler(this, &PassengerMenuForm::btnStandard_Click);
			// 
			// btnEconomic
			// 
			this->btnEconomic->Anchor = static_cast<System::Windows::Forms::AnchorStyles>(((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Bottom)
				| System::Windows::Forms::AnchorStyles::Left));
			this->btnEconomic->BackColor = System::Drawing::Color::White;
			this->btnEconomic->FlatStyle = System::Windows::Forms::FlatStyle::Popup;
			this->btnEconomic->Font = (gcnew System::Drawing::Font(L"Bahnschrift", 8, System::Drawing::FontStyle::Bold));
			this->btnEconomic->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(28)), static_cast<System::Int32>(static_cast<System::Byte>(33)),
				static_cast<System::Int32>(static_cast<System::Byte>(39)));
			this->btnEconomic->Location = System::Drawing::Point(164, 183);
			this->btnEconomic->Name = L"btnEconomic";
			this->btnEconomic->Size = System::Drawing::Size(75, 33);
			this->btnEconomic->TabIndex = 22;
			this->btnEconomic->Text = L"Economico";
			this->btnEconomic->UseVisualStyleBackColor = false;
			this->btnEconomic->Click += gcnew System::EventHandler(this, &PassengerMenuForm::btnEconomic_Click);
			// 
			// btnSearch
			// 
			this->btnSearch->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(28)), static_cast<System::Int32>(static_cast<System::Byte>(33)),
				static_cast<System::Int32>(static_cast<System::Byte>(39)));
			this->btnSearch->FlatStyle = System::Windows::Forms::FlatStyle::Popup;
			this->btnSearch->Font = (gcnew System::Drawing::Font(L"Bahnschrift", 20, System::Drawing::FontStyle::Bold));
			this->btnSearch->ForeColor = System::Drawing::SystemColors::ButtonHighlight;
			this->btnSearch->Location = System::Drawing::Point(122, 276);
			this->btnSearch->Name = L"btnSearch";
			this->btnSearch->Size = System::Drawing::Size(154, 44);
			this->btnSearch->TabIndex = 21;
			this->btnSearch->Text = L"Buscar";
			this->btnSearch->UseVisualStyleBackColor = false;
			this->btnSearch->Click += gcnew System::EventHandler(this, &PassengerMenuForm::btnSearch_Click);
			this->btnSearch->MouseDown += gcnew System::Windows::Forms::MouseEventHandler(this, &PassengerMenuForm::btnSearch_MouseDown);
			this->btnSearch->MouseLeave += gcnew System::EventHandler(this, &PassengerMenuForm::btnSearch_MouseLeave);
			this->btnSearch->MouseMove += gcnew System::Windows::Forms::MouseEventHandler(this, &PassengerMenuForm::btnSearch_MouseMove);
			// 
			// tbDistance
			// 
			this->tbDistance->Anchor = static_cast<System::Windows::Forms::AnchorStyles>(((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Bottom)
				| System::Windows::Forms::AnchorStyles::Left));
			this->tbDistance->Font = (gcnew System::Drawing::Font(L"Bahnschrift", 14.25F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->tbDistance->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(28)), static_cast<System::Int32>(static_cast<System::Byte>(33)),
				static_cast<System::Int32>(static_cast<System::Byte>(39)));
			this->tbDistance->Location = System::Drawing::Point(15, 186);
			this->tbDistance->Name = L"tbDistance";
			this->tbDistance->ReadOnly = true;
			this->tbDistance->Size = System::Drawing::Size(100, 30);
			this->tbDistance->TabIndex = 20;
			this->tbDistance->Text = L"    ------";
			// 
			// lblDestination
			// 
			this->lblDestination->AutoSize = true;
			this->lblDestination->Font = (gcnew System::Drawing::Font(L"Bahnschrift", 10, System::Drawing::FontStyle::Bold));
			this->lblDestination->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(28)), static_cast<System::Int32>(static_cast<System::Byte>(33)),
				static_cast<System::Int32>(static_cast<System::Byte>(39)));
			this->lblDestination->Location = System::Drawing::Point(232, 78);
			this->lblDestination->Name = L"lblDestination";
			this->lblDestination->Size = System::Drawing::Size(57, 17);
			this->lblDestination->TabIndex = 19;
			this->lblDestination->Text = L"Destino";
			// 
			// lblOrigin
			// 
			this->lblOrigin->AutoSize = true;
			this->lblOrigin->Font = (gcnew System::Drawing::Font(L"Bahnschrift", 10, System::Drawing::FontStyle::Bold));
			this->lblOrigin->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(28)), static_cast<System::Int32>(static_cast<System::Byte>(33)),
				static_cast<System::Int32>(static_cast<System::Byte>(39)));
			this->lblOrigin->Location = System::Drawing::Point(15, 78);
			this->lblOrigin->Name = L"lblOrigin";
			this->lblOrigin->Size = System::Drawing::Size(51, 17);
			this->lblOrigin->TabIndex = 17;
			this->lblOrigin->Text = L"Origen";
			// 
			// RequestTripTitle
			// 
			this->RequestTripTitle->Font = (gcnew System::Drawing::Font(L"Bahnschrift", 20, System::Drawing::FontStyle::Bold));
			this->RequestTripTitle->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(28)), static_cast<System::Int32>(static_cast<System::Byte>(33)),
				static_cast<System::Int32>(static_cast<System::Byte>(39)));
			this->RequestTripTitle->Location = System::Drawing::Point(8, 7);
			this->RequestTripTitle->Name = L"RequestTripTitle";
			this->RequestTripTitle->Size = System::Drawing::Size(220, 53);
			this->RequestTripTitle->TabIndex = 6;
			this->RequestTripTitle->Text = L"Solicitar Viaje";
			// 
			// queuePanel
			// 
			this->queuePanel->Anchor = static_cast<System::Windows::Forms::AnchorStyles>(((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Left)
				| System::Windows::Forms::AnchorStyles::Right));
			this->queuePanel->BackColor = System::Drawing::Color::White;
			this->queuePanel->Controls->Add(this->lblTypeTripText);
			this->queuePanel->Controls->Add(this->lblTypeTrip);
			this->queuePanel->Controls->Add(this->lblPriceNum);
			this->queuePanel->Controls->Add(this->lblPrice);
			this->queuePanel->Controls->Add(this->lblOriginDestination);
			this->queuePanel->Controls->Add(this->btnDecline);
			this->queuePanel->Controls->Add(this->btnAccept);
			this->queuePanel->Controls->Add(this->lblDriverDni);
			this->queuePanel->Controls->Add(this->lblDriverName);
			this->queuePanel->Controls->Add(this->lblFoundDriver);
			this->queuePanel->Controls->Add(this->ActualTripTitle);
			this->queuePanel->Controls->Add(this->lblNoTrip);
			this->queuePanel->Location = System::Drawing::Point(460, 209);
			this->queuePanel->Name = L"queuePanel";
			this->queuePanel->Size = System::Drawing::Size(584, 387);
			this->queuePanel->TabIndex = 8;
			this->queuePanel->Paint += gcnew System::Windows::Forms::PaintEventHandler(this, &PassengerMenuForm::queuePanel_Paint);
			// 
			// lblTypeTripText
			// 
			this->lblTypeTripText->Anchor = static_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Right));
			this->lblTypeTripText->BackColor = System::Drawing::Color::Transparent;
			this->lblTypeTripText->Font = (gcnew System::Drawing::Font(L"Bahnschrift", 24, System::Drawing::FontStyle::Bold));
			this->lblTypeTripText->ForeColor = System::Drawing::Color::LightGreen;
			this->lblTypeTripText->Location = System::Drawing::Point(348, 208);
			this->lblTypeTripText->Name = L"lblTypeTripText";
			this->lblTypeTripText->Size = System::Drawing::Size(208, 59);
			this->lblTypeTripText->TabIndex = 48;
			this->lblTypeTripText->Text = L"Standard";
			this->lblTypeTripText->TextAlign = System::Drawing::ContentAlignment::TopCenter;
			this->lblTypeTripText->Visible = false;
			// 
			// lblTypeTrip
			// 
			this->lblTypeTrip->Anchor = static_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Right));
			this->lblTypeTrip->BackColor = System::Drawing::Color::Transparent;
			this->lblTypeTrip->Font = (gcnew System::Drawing::Font(L"Bahnschrift", 22, System::Drawing::FontStyle::Bold));
			this->lblTypeTrip->ForeColor = System::Drawing::Color::DarkGray;
			this->lblTypeTrip->Location = System::Drawing::Point(332, 164);
			this->lblTypeTrip->Name = L"lblTypeTrip";
			this->lblTypeTrip->Size = System::Drawing::Size(236, 47);
			this->lblTypeTrip->TabIndex = 47;
			this->lblTypeTrip->Text = L"Tipo de Viaje";
			this->lblTypeTrip->TextAlign = System::Drawing::ContentAlignment::TopCenter;
			this->lblTypeTrip->Visible = false;
			// 
			// lblPriceNum
			// 
			this->lblPriceNum->BackColor = System::Drawing::Color::Transparent;
			this->lblPriceNum->Font = (gcnew System::Drawing::Font(L"Bahnschrift", 24, System::Drawing::FontStyle::Bold));
			this->lblPriceNum->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(24)), static_cast<System::Int32>(static_cast<System::Byte>(27)),
				static_cast<System::Int32>(static_cast<System::Byte>(31)));
			this->lblPriceNum->Location = System::Drawing::Point(6, 209);
			this->lblPriceNum->Name = L"lblPriceNum";
			this->lblPriceNum->Size = System::Drawing::Size(244, 59);
			this->lblPriceNum->TabIndex = 46;
			this->lblPriceNum->Text = L"S/.0";
			this->lblPriceNum->TextAlign = System::Drawing::ContentAlignment::TopCenter;
			this->lblPriceNum->Visible = false;
			// 
			// lblPrice
			// 
			this->lblPrice->BackColor = System::Drawing::Color::Transparent;
			this->lblPrice->Font = (gcnew System::Drawing::Font(L"Bahnschrift", 22, System::Drawing::FontStyle::Bold));
			this->lblPrice->ForeColor = System::Drawing::Color::DarkGray;
			this->lblPrice->Location = System::Drawing::Point(9, 164);
			this->lblPrice->Name = L"lblPrice";
			this->lblPrice->Size = System::Drawing::Size(238, 43);
			this->lblPrice->TabIndex = 45;
			this->lblPrice->Text = L"Precio";
			this->lblPrice->TextAlign = System::Drawing::ContentAlignment::TopCenter;
			this->lblPrice->Visible = false;
			// 
			// lblOriginDestination
			// 
			this->lblOriginDestination->Anchor = static_cast<System::Windows::Forms::AnchorStyles>(((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Left)
				| System::Windows::Forms::AnchorStyles::Right));
			this->lblOriginDestination->BackColor = System::Drawing::Color::Transparent;
			this->lblOriginDestination->Font = (gcnew System::Drawing::Font(L"Bahnschrift", 22, System::Drawing::FontStyle::Bold));
			this->lblOriginDestination->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(28)),
				static_cast<System::Int32>(static_cast<System::Byte>(33)), static_cast<System::Int32>(static_cast<System::Byte>(39)));
			this->lblOriginDestination->Location = System::Drawing::Point(3, 107);
			this->lblOriginDestination->Name = L"lblOriginDestination";
			this->lblOriginDestination->Size = System::Drawing::Size(578, 40);
			this->lblOriginDestination->TabIndex = 44;
			this->lblOriginDestination->Text = L"Origen -> Destino";
			this->lblOriginDestination->TextAlign = System::Drawing::ContentAlignment::TopCenter;
			this->lblOriginDestination->Visible = false;
			// 
			// lblNoTrip
			// 
			this->lblNoTrip->Anchor = static_cast<System::Windows::Forms::AnchorStyles>(((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Left)
				| System::Windows::Forms::AnchorStyles::Right));
			this->lblNoTrip->BackColor = System::Drawing::Color::Transparent;
			this->lblNoTrip->Font = (gcnew System::Drawing::Font(L"Bahnschrift", 20, System::Drawing::FontStyle::Bold));
			this->lblNoTrip->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(28)), static_cast<System::Int32>(static_cast<System::Byte>(33)),
				static_cast<System::Int32>(static_cast<System::Byte>(39)));
			this->lblNoTrip->Location = System::Drawing::Point(1, 137);
			this->lblNoTrip->Name = L"lblNoTrip";
			this->lblNoTrip->Size = System::Drawing::Size(581, 71);
			this->lblNoTrip->TabIndex = 43;
			this->lblNoTrip->Text = L"No hay ningun viaje en curso\r\n...\r\n";
			this->lblNoTrip->TextAlign = System::Drawing::ContentAlignment::TopCenter;
			// 
			// btnDecline
			// 
			this->btnDecline->Anchor = static_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Right));
			this->btnDecline->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(28)), static_cast<System::Int32>(static_cast<System::Byte>(33)),
				static_cast<System::Int32>(static_cast<System::Byte>(39)));
			this->btnDecline->FlatStyle = System::Windows::Forms::FlatStyle::Popup;
			this->btnDecline->Font = (gcnew System::Drawing::Font(L"Bahnschrift", 20, System::Drawing::FontStyle::Bold));
			this->btnDecline->ForeColor = System::Drawing::SystemColors::ButtonHighlight;
			this->btnDecline->Location = System::Drawing::Point(319, 303);
			this->btnDecline->Name = L"btnDecline";
			this->btnDecline->Size = System::Drawing::Size(154, 44);
			this->btnDecline->TabIndex = 42;
			this->btnDecline->Text = L"Rechazar";
			this->btnDecline->UseVisualStyleBackColor = false;
			this->btnDecline->Visible = false;
			this->btnDecline->Click += gcnew System::EventHandler(this, &PassengerMenuForm::btnDecline_Click);
			// 
			// btnAccept
			// 
			this->btnAccept->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(28)), static_cast<System::Int32>(static_cast<System::Byte>(33)),
				static_cast<System::Int32>(static_cast<System::Byte>(39)));
			this->btnAccept->FlatStyle = System::Windows::Forms::FlatStyle::Popup;
			this->btnAccept->Font = (gcnew System::Drawing::Font(L"Bahnschrift", 20, System::Drawing::FontStyle::Bold));
			this->btnAccept->ForeColor = System::Drawing::SystemColors::ButtonHighlight;
			this->btnAccept->Location = System::Drawing::Point(113, 303);
			this->btnAccept->MaximumSize = System::Drawing::Size(194, 44);
			this->btnAccept->Name = L"btnAccept";
			this->btnAccept->Size = System::Drawing::Size(154, 44);
			this->btnAccept->TabIndex = 27;
			this->btnAccept->Text = L"Aceptar";
			this->btnAccept->UseVisualStyleBackColor = false;
			this->btnAccept->Visible = false;
			this->btnAccept->Click += gcnew System::EventHandler(this, &PassengerMenuForm::btnAccept_Click);
			// 
			// lblDriverDni
			// 
			this->lblDriverDni->Anchor = static_cast<System::Windows::Forms::AnchorStyles>(((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Left)
				| System::Windows::Forms::AnchorStyles::Right));
			this->lblDriverDni->BackColor = System::Drawing::Color::Transparent;
			this->lblDriverDni->Font = (gcnew System::Drawing::Font(L"Bahnschrift", 18, System::Drawing::FontStyle::Bold));
			this->lblDriverDni->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(28)), static_cast<System::Int32>(static_cast<System::Byte>(33)),
				static_cast<System::Int32>(static_cast<System::Byte>(39)));
			this->lblDriverDni->Location = System::Drawing::Point(177, 257);
			this->lblDriverDni->Name = L"lblDriverDni";
			this->lblDriverDni->Size = System::Drawing::Size(222, 28);
			this->lblDriverDni->TabIndex = 41;
			this->lblDriverDni->Text = L"dni";
			this->lblDriverDni->TextAlign = System::Drawing::ContentAlignment::TopCenter;
			this->lblDriverDni->Visible = false;
			// 
			// lblDriverName
			// 
			this->lblDriverName->Anchor = static_cast<System::Windows::Forms::AnchorStyles>(((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Left)
				| System::Windows::Forms::AnchorStyles::Right));
			this->lblDriverName->Font = (gcnew System::Drawing::Font(L"Bahnschrift", 20, System::Drawing::FontStyle::Bold));
			this->lblDriverName->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(24)), static_cast<System::Int32>(static_cast<System::Byte>(27)),
				static_cast<System::Int32>(static_cast<System::Byte>(31)));
			this->lblDriverName->Location = System::Drawing::Point(15, 145);
			this->lblDriverName->Name = L"lblDriverName";
			this->lblDriverName->Size = System::Drawing::Size(566, 57);
			this->lblDriverName->TabIndex = 40;
			this->lblDriverName->Text = L"Conductor";
			this->lblDriverName->TextAlign = System::Drawing::ContentAlignment::TopCenter;
			this->lblDriverName->Visible = false;
			// 
			// lblFoundDriver
			// 
			this->lblFoundDriver->Anchor = static_cast<System::Windows::Forms::AnchorStyles>(((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Left)
				| System::Windows::Forms::AnchorStyles::Right));
			this->lblFoundDriver->Font = (gcnew System::Drawing::Font(L"Bahnschrift", 18, System::Drawing::FontStyle::Bold));
			this->lblFoundDriver->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(28)), static_cast<System::Int32>(static_cast<System::Byte>(33)),
				static_cast<System::Int32>(static_cast<System::Byte>(39)));
			this->lblFoundDriver->Location = System::Drawing::Point(3, 43);
			this->lblFoundDriver->Name = L"lblFoundDriver";
			this->lblFoundDriver->Size = System::Drawing::Size(578, 48);
			this->lblFoundDriver->TabIndex = 39;
			this->lblFoundDriver->Text = L"Se ha encontrado un conductor perfecto para ti!!!";
			this->lblFoundDriver->TextAlign = System::Drawing::ContentAlignment::TopCenter;
			this->lblFoundDriver->Visible = false;
			// 
			// pictureBoxIcon
			// 
			this->pictureBoxIcon->BackColor = System::Drawing::Color::Transparent;
			this->pictureBoxIcon->BackgroundImageLayout = System::Windows::Forms::ImageLayout::Center;
			this->pictureBoxIcon->Cursor = System::Windows::Forms::Cursors::Hand;
			this->pictureBoxIcon->Location = System::Drawing::Point(22, -27);
			this->pictureBoxIcon->Name = L"pictureBoxIcon";
			this->pictureBoxIcon->Size = System::Drawing::Size(75, 129);
			this->pictureBoxIcon->SizeMode = System::Windows::Forms::PictureBoxSizeMode::CenterImage;
			this->pictureBoxIcon->TabIndex = 3;
			this->pictureBoxIcon->TabStop = false;
			this->pictureBoxIcon->Click += gcnew System::EventHandler(this, &PassengerMenuForm::pictureBoxIcon_Click);
			// 
			// lblLYNX
			// 
			this->lblLYNX->Font = (gcnew System::Drawing::Font(L"Bahnschrift", 22, System::Drawing::FontStyle::Bold));
			this->lblLYNX->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(24)), static_cast<System::Int32>(static_cast<System::Byte>(27)),
				static_cast<System::Int32>(static_cast<System::Byte>(31)));
			this->lblLYNX->Location = System::Drawing::Point(91, 18);
			this->lblLYNX->Name = L"lblLYNX";
			this->lblLYNX->Size = System::Drawing::Size(84, 40);
			this->lblLYNX->TabIndex = 0;
			this->lblLYNX->Text = L"LYNX";
			// 
			// pnlTopBar
			// 
			this->pnlTopBar->Anchor = static_cast<System::Windows::Forms::AnchorStyles>(((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Left)
				| System::Windows::Forms::AnchorStyles::Right));
			this->pnlTopBar->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(6)), static_cast<System::Int32>(static_cast<System::Byte>(98)),
				static_cast<System::Int32>(static_cast<System::Byte>(70)));
			this->pnlTopBar->Controls->Add(this->pictureBoxIcon);
			this->pnlTopBar->Controls->Add(this->lblLYNX);
			this->pnlTopBar->Location = System::Drawing::Point(0, 0);
			this->pnlTopBar->Name = L"pnlTopBar";
			this->pnlTopBar->Size = System::Drawing::Size(1480, 78);
			this->pnlTopBar->TabIndex = 17;
			// 
			// label1
			// 
			this->label1->BackColor = System::Drawing::Color::Red;
			this->label1->Location = System::Drawing::Point(0, 193);
			this->label1->Name = L"label1";
			this->label1->Size = System::Drawing::Size(1480, 14);
			this->label1->TabIndex = 18;
			this->label1->Visible = false;
			// 
			// label2
			// 
			this->label2->BackColor = System::Drawing::Color::Red;
			this->label2->Location = System::Drawing::Point(0, 77);
			this->label2->Name = L"label2";
			this->label2->Size = System::Drawing::Size(1480, 14);
			this->label2->TabIndex = 19;
			this->label2->Visible = false;
			// 
			// label3
			// 
			this->label3->BackColor = System::Drawing::Color::Red;
			this->label3->Location = System::Drawing::Point(0, 599);
			this->label3->Name = L"label3";
			this->label3->Size = System::Drawing::Size(1480, 14);
			this->label3->TabIndex = 20;
			this->label3->Visible = false;
			// 
			// PassengerMenuForm
			// 
			this->AutoScaleDimensions = System::Drawing::SizeF(6, 13);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->ClientSize = System::Drawing::Size(1480, 920);
			this->Controls->Add(this->label3);
			this->Controls->Add(this->label2);
			this->Controls->Add(this->label1);
			this->Controls->Add(this->pnlTopBar);
			this->Controls->Add(this->vehiclePanel);
			this->Controls->Add(this->manualPanel);
			this->Controls->Add(this->topPanel);
			this->Controls->Add(this->profilePanel);
			this->Controls->Add(this->queuePanel);
			this->Name = L"PassengerMenuForm";
			this->Text = L"LYNX | Pasajero";
			this->Activated += gcnew System::EventHandler(this, &PassengerMenuForm::PassengerMenuForm_Activated);
			this->Load += gcnew System::EventHandler(this, &PassengerMenuForm::PassengerMenuForm_Load);
			this->KeyDown += gcnew System::Windows::Forms::KeyEventHandler(this, &PassengerMenuForm::PassengerMenuForm_KeyDown);
			this->Resize += gcnew System::EventHandler(this, &PassengerMenuForm::PassengerMenuForm_Resize);
			this->vehiclePanel->ResumeLayout(false);
			this->vehiclePanel->PerformLayout();
			this->manualPanel->ResumeLayout(false);
			this->topPanel->ResumeLayout(false);
			this->profilePanel->ResumeLayout(false);
			this->profilePanel->PerformLayout();
			this->queuePanel->ResumeLayout(false);
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->pictureBoxIcon))->EndInit();
			this->pnlTopBar->ResumeLayout(false);
			this->ResumeLayout(false);

		}
	#pragma endregion

		// DATOS PUBLICOS DEL PASAJERO LOGUEADO
	public:
		String^ dni = "";
		String^ name = "";
		String^ password = "";

		// ESTADO INTERNO
	private:
		System::Drawing::Size normalSize;
		System::Drawing::Point normalLocation;
		System::Windows::Forms::FormWindowState normalState;

		//
		// Configuracion global del form
		//
		void ConfigureForm()
		{
			this->CenterToScreen();
			this->KeyPreview = true;
			this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedSingle;
			this->MaximizeBox = false;

			try { this->Icon = gcnew System::Drawing::Icon("./resources/LYNX_image.ico"); }
			catch (...) {}
		}

		//
		// Helpers internos
		//
		// Carga los datos del pasajero desde authManager usando el DNI logueado
		void LoadPassengerData()
		{
			if (authManager == nullptr || String::IsNullOrEmpty(loggedPassengerDni))
				return;

			String^ passengerDni = loggedPassengerDni;
			std::string dniStr = msclr::interop::marshal_as<std::string>(passengerDni);

			Passenger p = authManager->getUserByDni(dniStr);

			if (p.getDni() == "")
				return;

			this->dni = gcnew String(p.getDni().c_str());
			this->name = gcnew String(p.getName().c_str());
			this->password = gcnew String(p.getPassword().c_str());

			// Actualizar UI de perfil
			this->lblName->Text = name;
			this->lblDni->Text = dni;
			this->lblID->Text = gcnew String(p.getPassengerId().c_str());
			this->lblRating->Text = String::Format("{0:F1}", p.getRating());
			this->lblNumTrips->Text = gcnew String(std::to_string(p.getTotalTrips()).c_str());
			this->lblNumSpent->Text = String::Format("S/.{0:F2}", p.getTotalSpent());
			this->topTitle->Text = L"Bienvenido " + name;
		}

		// Muestra el panel de perfil y oculta el de edicion
		void ShowProfilePanel()
		{
			this->lblDni->Visible = true;
			this->lblName->Visible = true;
			this->ProfileTitle->Visible = true;
			this->lblID->Visible = true;
			this->lblNumSpent->Visible = true;
			this->lblNumTrips->Visible = true;
			this->lblSpent->Visible = true;
			this->lblTrips->Visible = true;
			this->lblRating->Visible = true;
			this->btnUpdate->Visible = true;
			this->btnUpdate->Enabled = true;

			this->lblUpdateProfile->Visible = false;
			this->lblNewName->Visible = false;
			this->tbNewName->Visible = false;
			this->lblNewPassword->Visible = false;
			this->tbNewPassword->Visible = false;
			this->lblPastPassword->Visible = false;
			this->tbPastPassword->Visible = false;
			this->btnConfirm->Visible = false;
			this->btnConfirm->Enabled = false;
		}

		// Muestra el panel de edicion y oculta el de perfil
		void ShowEditPanel()
		{
			this->lblDni->Visible = false;
			this->lblName->Visible = false;
			this->ProfileTitle->Visible = false;
			this->lblID->Visible = false;
			this->lblNumSpent->Visible = false;
			this->lblNumTrips->Visible = false;
			this->lblSpent->Visible = false;
			this->lblTrips->Visible = false;
			this->lblRating->Visible = false;
			this->btnUpdate->Visible = false;
			this->btnUpdate->Enabled = false;

			this->lblUpdateProfile->Visible = true;
			this->lblNewName->Visible = true;
			this->tbNewName->Visible = true;
			this->lblNewPassword->Visible = true;
			this->tbNewPassword->Visible = true;
			this->lblPastPassword->Visible = true;
			this->tbPastPassword->Visible = true;
			this->btnConfirm->Visible = true;
			this->btnConfirm->Enabled = true;
		}

		// Buscar viaje activo de un pasajero
		Trip buscarViajeActivoDePasajero(TripManager& tripMgr, const string& dni)
		{
			for (int i = 0; i < tripMgr.getActiveTrips().getSize(); i++) {
				Trip t = tripMgr.getActiveTrips().get(i);
				if (t.getPassengerDni() == dni) return t;
			}
			return Trip();
		}

		void LoadCityCombos()
		{
			//cbOrigin->Items->Clear();
			//cbDestination->Items->Clear();

			cbOrigin->Text = "Seleccione origen";
			cbDestination->Text = "Seleccione destino";
			tbDistance->Text = " ------";
			

			if (tripManager == nullptr)
				return;

			vector<string> cities = tripManager->getCityNames();

			for (int i = 0; i < (int)cities.size(); i++)
			{
				String^ city = gcnew String(cities[i].c_str());
				cbOrigin->Items->Add(city);
				cbDestination->Items->Add(city);
			}

		}

		System::Void cbOrigin_Leave(System::Object^ sender, System::EventArgs^ e) {
			
			if (cbOrigin->Text->Trim() == ""){
				cbOrigin->Font = gcnew System::Drawing::Font("Bahnschrift SemiBold", 12);
				cbOrigin->Text = "Seleccione origen";
			}
			
		}

		System::Void cbDestination_Leave(System::Object^ sender, System::EventArgs^ e) {
			if (cbDestination->Text->Trim() == "") {
				cbDestination->Font = gcnew System::Drawing::Font("Bahnschrift SemiBold", 12);
				cbDestination->Text = "Seleccione destino";
			}
		}

		bool TryUpdateRouteDistance(bool showMessages)
		{
			if (tripManager == nullptr)
				return false;

			String^ originText = this->cbOrigin->Text->Trim();
			String^ destinationText = this->cbDestination->Text->Trim();

			if (originText == "" || destinationText == "")
			{
				this->tbDistance->Text = " ------";
				return false;
			}

			string origen = msclr::interop::marshal_as<std::string>(originText);
			string destino = msclr::interop::marshal_as<std::string>(destinationText);

			TripManager::RouteResult route = tripManager->validateRoute(origen, destino);

			if (!route.connected && origen == "Seleccione origen" && destino == "Seleccione destino")
			{
				this->tbDistance->Text = " ------";
					if (showMessages)
						MessageBox::Show("Seleccione una ciudad de origen y destino.", "Solicitar Viaje", MessageBoxButtons::OK);
					return false;
			}

			if (!route.originExists)
			{
				this->tbDistance->Text = " ------";
				if (showMessages)
					MessageBox::Show("La ciudad de origen no existe.", "Solicitar Viaje", MessageBoxButtons::OK);
				return false;
			}

			if (!route.destinationExists)
			{
				this->tbDistance->Text = " ------";
				if (showMessages)
					MessageBox::Show("La ciudad de destino no existe.", "Solicitar Viaje", MessageBoxButtons::OK);
				return false;
			}

			if (!route.connected)
			{
				
				this->tbDistance->Text = " ------";
				if (showMessages)
					MessageBox::Show("No existe una ruta permitida entre esas ciudades.", "Solicitar Viaje", MessageBoxButtons::OK);
				return false;
			}

			distance = (float)route.kilometers;
			this->tbDistance->Text = String::Format("{0:F2}", route.kilometers);
			return true;
		}

		System::Void RouteCombo_Changed(System::Object^ sender, System::EventArgs^ e)
		{
			TryUpdateRouteDistance(false);
		}

		System::Void RouteComboDestiny_Changed(System::Object^ sender, System::EventArgs^ e) {
			TryUpdateRouteDistance(false);
		}

		//
		// Load Form
		//
		System::Void PassengerMenuForm_Load(System::Object^ sender, System::EventArgs^ e)
		{
			normalSize = this->Size;
			normalLocation = this->Location;
			normalState = this->WindowState;
			this->btnConfirm->Enabled = false;

			// Cargar imagen de la barra LYNX
			try {
				this->Icon = gcnew System::Drawing::Icon("./resources/LYNX_image.ico");
				this->pictureBoxIcon->Image = System::Drawing::Image::FromFile("resources/LYNX_image.png");
				this->pictureBoxIcon->SizeMode = System::Windows::Forms::PictureBoxSizeMode::Zoom;
			}
			catch (...) {}

			// Cargar datos del pasajero desde authManager
			LoadPassengerData();

			FormsStatus::SaveWindow(this);
			if (FormsStatus::isFullscreen)
				FormsStatus::ApplyWindow(this);


			//Verificar si hay un viaje activo para mostrarlo en pantalla
			Trip activeT;
			String^ a = this->dni;

			if ((activeT = buscarViajeActivoDePasajero(*tripManager, msclr::interop::marshal_as<std::string>(a))).getTripId() != "") {
				String^ o = gcnew System::String(activeT.getOrigin().c_str());
				String^ d = gcnew System::String(activeT.getDestination().c_str());
				float price = activeT.getPrice();

				this->lblOriginDestination->Text = o + " -> " + d;
				this->lblPriceNum->Text = L"S/." + price;
				this->lblOriginDestination->Visible = true;
				switch (activeT.getTipe()) {
				case 1:
					this->lblTypeTripText->Text = "Economico";
					this->lblTypeTripText->ForeColor = System::Drawing::Color::LightGreen;
					break;
				case 2:
					this->lblTypeTripText->Text = "Standard";
					this->lblTypeTripText->ForeColor = System::Drawing::Color::LightSteelBlue;
					break;
				case 3:
					this->lblTypeTripText->Text = "Premium";
					this->lblTypeTripText->ForeColor = System::Drawing::Color::Goldenrod;
					break;
				}
				this->lblPrice->Visible = true;
				this->lblPriceNum->Visible = true;
				this->lblTypeTrip->Visible = true;
				this->lblTypeTripText->Visible = true;
				this->ActualTripTitle->Visible = true;

				this->lblNoTrip->Visible = false;
			}

			// Vacia el contenedor de bloques del historial
			this->flowLayoutPnlHistorialDeViajes->Controls->Clear();

			// Se genera el vector de todos los viajes para conseguir los del usuario
			std::vector<Trip> historial = exportarHistoryTrips(*tripManager);

			// Filtramos e insertamos los viajes en el panel
			for (int i = 0; i < historial.size(); i++) {
				// Solo mostramos en el historial los viajes que le pertenecen al DNI del pasajero logueado
				if (historial[i].getPassengerDni() == msclr::interop::marshal_as<std::string>(a)) {
					AgregarBloqueHistorial(historial[i]);
				}
			}

		}

		//
		// Tipo de viaje: seleccion de boton
		//
			//Cambiar el color del boton economico y los demas los pone en predeterminado, aparte de asignar el valor al tipo
		System::Void btnEconomic_Click(System::Object^ sender, System::EventArgs^ e) {
			this->btnEconomic->BackColor = System::Drawing::Color::FromArgb(28, 33, 39);
			this->btnEconomic->ForeColor = System::Drawing::Color::LightGreen;
			this->btnStandard->BackColor = System::Drawing::Color::White;
			this->btnStandard->ForeColor = System::Drawing::Color::FromArgb(28, 33, 39);
			this->btnPremium->BackColor = System::Drawing::Color::White;
			this->btnPremium->ForeColor = System::Drawing::Color::FromArgb(28, 33, 39);
			type = 1;
		}

		//Cambiar el color del boton standard y los demas los pone en predeterminado, aparte de asignar el valor al tipo
		System::Void btnStandard_Click(System::Object^ sender, System::EventArgs^ e) {
			this->btnEconomic->BackColor = System::Drawing::Color::White;
			this->btnEconomic->ForeColor = System::Drawing::Color::FromArgb(28, 33, 39);
			this->btnStandard->BackColor = System::Drawing::Color::FromArgb(28, 33, 39);
			this->btnStandard->ForeColor = System::Drawing::Color::LightSteelBlue;
			this->btnPremium->BackColor = System::Drawing::Color::White;
			this->btnPremium->ForeColor = System::Drawing::Color::FromArgb(28, 33, 39);
			type = 2;
		}

		//Cambiar el color del boton premium y los demas los pone en predeterminado, aparte de asignar el valor al tipo
		System::Void btnPremium_Click(System::Object^ sender, System::EventArgs^ e) {
			this->btnPremium->BackColor = System::Drawing::Color::FromArgb(28, 33, 39);
			this->btnPremium->ForeColor = System::Drawing::Color::Goldenrod;
			this->btnStandard->BackColor = System::Drawing::Color::White;
			this->btnStandard->ForeColor = System::Drawing::Color::FromArgb(28, 33, 39);
			this->btnEconomic->BackColor = System::Drawing::Color::White;
			this->btnEconomic->ForeColor = System::Drawing::Color::FromArgb(28, 33, 39);
			type = 3;
		}

		//
		// Buscar viaje
		//

	private:
		String^ origin;
		String^ destination;
		String^ driverName;
		String^ driverDni;
		string fechaActual()
		{
			std::time_t now = std::time(nullptr);
			std::tm localTime{};
			localtime_s(&localTime, &now);
			char buffer[16];
			std::strftime(buffer, sizeof(buffer), "%d/%m/%Y", &localTime);
			return buffer;
		}
		float calcPrice(int tipo, float km) {
			float tarifa = 0.0f;
			float price = 0;

			if (tipo == 1) tarifa = 1.20f;
			else if (tipo == 2) tarifa = 1.80f;
			else tarifa = 2.50f;

			price = tarifa * km + 3.0f;

			return price;
		}

		int type = 0;
		int originalType = 0;
		float distance = 0;

		bool isNaNString(const std::string& str) {
			std::istringstream iss(str);
			double num;
			return !(iss >> num && iss.eof());
		}
	private:

		//buscar viaje
		System::Void btnSearch_Click(System::Object^ sender, System::EventArgs^ e) {
			
			String^ originText = this->cbOrigin->Text->Trim();
			String^ destinationText = this->cbDestination->Text->Trim();

			if (originText == "" || destinationText == "" || type == 0)
			{
				MessageBox::Show("Seleccione origen, destino y tipo de viaje.", "Solicitar Viaje", MessageBoxButtons::OK);
				return;
			}

			if (!TryUpdateRouteDistance(true))
				return;

			origin = originText;
			destination = destinationText;
			
			//Busca al mejor conductor
			string bestDriverDni = tripManager->matchBestDriver(*authManager);
			Driver bestDriver = authManager->getDriverByDni(bestDriverDni);
			string bestDriverName = bestDriver.getName();

			driverName = gcnew System::String(bestDriverName.c_str());
			driverDni = gcnew System::String(bestDriverDni.c_str());

			//Basicamente muestra todo lo que es el conductor encontrado y quita lo demas que estaba en la pantalla de viaje en curso
			this->lblDriverName->Text = gcnew System::String(bestDriverName.c_str());;
			this->lblDriverDni->Text = L"DNI: " + gcnew System::String(bestDriverDni.c_str());;

			this->lblFoundDriver->Visible = true;
			this->lblDriverName->Visible = true;
			this->lblDriverDni->Visible = true;
			this->btnAccept->Visible = true;
			this->btnDecline->Visible = true;

			this->lblNoTrip->Visible = false;

			this->ActualTripTitle->Visible = false;
			this->lblPrice->Visible = false;
			this->lblPriceNum->Visible = false;
			this->lblTypeTrip->Visible = false;
			this->lblTypeTripText->Visible = false;
			this->ActualTripTitle->Visible = false;
			this->lblOriginDestination->Visible = false;

			//limpia el apartado de solicitar viaje
			//this->tbOrigin->Text = "";
			//this->tbDestination->Text = "";
			this->tbDistance->Text = "";
			//asigna variable del tipo de viaje para guardarla y usarla en otras funciones
			originalType = type;
			type = 0;
			//Todos los botones a su color predeterminado
			this->btnStandard->BackColor = System::Drawing::Color::White;
			this->btnStandard->ForeColor = System::Drawing::Color::FromArgb(28, 33, 39);
			this->btnEconomic->BackColor = System::Drawing::Color::White;
			this->btnEconomic->ForeColor = System::Drawing::Color::FromArgb(28, 33, 39);
			this->btnPremium->BackColor = System::Drawing::Color::White;
			this->btnPremium->ForeColor = System::Drawing::Color::FromArgb(28, 33, 39);
			
		}


		//Animacion para el boton de buscar
		System::Void btnSearch_MouseDown(System::Object^ sender, System::Windows::Forms::MouseEventArgs^ e) {
			this->btnSearch->BackColor = System::Drawing::Color::White;
			this->btnSearch->ForeColor = System::Drawing::Color::FromArgb(28, 33, 39);
		}

		System::Void btnSearch_MouseMove(System::Object^ sender, System::Windows::Forms::MouseEventArgs^ e) {
			this->btnSearch->BackColor = System::Drawing::Color::SeaGreen;
			this->btnSearch->ForeColor = System::Drawing::Color::FromArgb(28, 33, 39);
		}

		System::Void btnSearch_MouseLeave(System::Object^ sender, System::EventArgs^ e) {
			this->btnSearch->BackColor = System::Drawing::Color::FromArgb(28, 33, 39);
			this->btnSearch->ForeColor = System::Drawing::Color::White;
		}

		//
		// Perfil: mostrar / editar
		//
		System::Void btnUpdate_Click(System::Object^ sender, System::EventArgs^ e) {
			ShowEditPanel();
		}
		//Animacion para el boton de Actualizar
		System::Void btnUpdate_MouseEnter(System::Object^ sender, System::EventArgs^ e) {
			this->btnUpdate->BackColor = System::Drawing::Color::SeaGreen;
			this->btnUpdate->ForeColor = System::Drawing::Color::FromArgb(28, 33, 39);
		}

		System::Void btnUpdate_MouseLeave(System::Object^ sender, System::EventArgs^ e) {
			this->btnUpdate->BackColor = System::Drawing::Color::FromArgb(28, 33, 39);
			this->btnUpdate->ForeColor = System::Drawing::SystemColors::ButtonHighlight;
		}

		// btnConfirm: valida, actualiza en authManager y refresca UI
		System::Void btnConfirm_Click(System::Object^ sender, System::EventArgs^ e)
		{
			String^ newname = this->tbNewName->Text->Trim();
			String^ newpassword = this->tbNewPassword->Text;
			String^ pastpassword = this->tbPastPassword->Text;

			// Validar campos vacios
			if (newname->Length == 0 || newpassword->Length == 0 || pastpassword->Length == 0) {
				MessageBox::Show("Por favor llene todos los campos", "Actualizar Perfil", MessageBoxButtons::OK);
				return;
			}

			// Validar contrasena anterior
			if (pastpassword != password) {
				MessageBox::Show("Contrasena anterior incorrecta", "Actualizar Perfil", MessageBoxButtons::OK);
				return;
			}

			// Actualizar en authManager (persiste en archivo)
			if (authManager != nullptr) {
				String^ currentDni = dni;
				std::string dniStr = msclr::interop::marshal_as<std::string>(currentDni);
				std::string newNameStr = msclr::interop::marshal_as<std::string>(newname);
				std::string newPassStr = msclr::interop::marshal_as<std::string>(newpassword);
				authManager->updatePassengerData(dniStr, newNameStr, newPassStr);
			}

			// Actualizar variables locales
			name = newname;
			password = newpassword;  // contrasena NUEVA, no la vieja

			// Refrescar UI
			this->lblName->Text = name;
			this->topTitle->Text = L"Bienvenido " + name;

			// Limpiar campos de edicion
			this->tbNewName->Text = "";
			this->tbNewPassword->Text = "";
			this->tbPastPassword->Text = "";

			ShowProfilePanel();
			MessageBox::Show("Perfil actualizado correctamente", "Actualizar Perfil", MessageBoxButtons::OK);
		}

		//
		// Viaje actual: paint, aceptar, finalizar
		//
		System::Void queuePanel_Paint(System::Object^ sender, System::Windows::Forms::PaintEventArgs^ e)
		{
		}

		//
		// Fullscreen: F11 activa/desactiva, ESC sale si esta en fullscreen
		//
		System::Void PassengerMenuForm_KeyDown(System::Object^ sender, System::Windows::Forms::KeyEventArgs^ e)
		{
			if (e->KeyCode == System::Windows::Forms::Keys::F11)
			{
				if (!FormsStatus::isFullscreen)
				{
					normalSize = this->Size;
					normalLocation = this->Location;
					normalState = this->WindowState;
					FormsStatus::SaveWindow(this);
					this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::None;
					this->WindowState = System::Windows::Forms::FormWindowState::Maximized;
					FormsStatus::isFullscreen = true;

					// ACTUALIZAR PANELES EXISTENTES A FULLSCREEN
					for (int i = 0; i < flowLayoutPnlHistorialDeViajes->Controls->Count; i++) {
						flowLayoutPnlHistorialDeViajes->Controls[i]->Width = 1863;
					}
				}
				else
				{
					this->WindowState = System::Windows::Forms::FormWindowState::Normal;
					this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedSingle;
					this->Size = FormsStatus::normalSize;
					this->Location = FormsStatus::normalLocation;
					FormsStatus::isFullscreen = false;

					// ACTUALIZAR PANELES EXISTENTES A NORMAL (Cambia el 800 por el tuyo)
					for (int i = 0; i < flowLayoutPnlHistorialDeViajes->Controls->Count; i++) {
						flowLayoutPnlHistorialDeViajes->Controls[i]->Width = 1430;
					}
				}
			}

			if (e->KeyCode == System::Windows::Forms::Keys::Escape && FormsStatus::isFullscreen)
			{
				this->WindowState = System::Windows::Forms::FormWindowState::Normal;
				this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedSingle;
				this->Size = FormsStatus::normalSize;
				this->Location = FormsStatus::normalLocation;
				FormsStatus::isFullscreen = false;

				// ACTUALIZAR PANELES EXISTENTES A NORMAL (Cambia el 800 por el tuyo)
				for (int i = 0; i < flowLayoutPnlHistorialDeViajes->Controls->Count; i++) {
					flowLayoutPnlHistorialDeViajes->Controls[i]->Width = 1430;
				}
			}
		}

		//
		// Click functions
		//


		// topTitle: sin accion (placeholder)
		System::Void topTitle_Click(System::Object^ sender, System::EventArgs^ e) {}

	public:
		vector<Trip> exportarWaitingTrips(TripManager& tripMgr)
		{
			vector<Trip> lista;
			auto waitingQueue = tripMgr.getWaitingQueue();

			while (!waitingQueue.isEmpty()) {
				Trip t = waitingQueue.getFront();
				lista.push_back(t);
				waitingQueue.dequeue();
			}
			return lista;
		}

		// exportarActiveTrips: pasa los viajes activos de la lista doble a vector
		vector<Trip> exportarActiveTrips(TripManager& tripMgr)
		{
			vector<Trip> lista;
			for (int i = 0; i < tripMgr.getActiveTrips().getSize(); i++) {
				lista.push_back(tripMgr.getActiveTrips().get(i));
			}
			return lista;
		}

		// exportarHistoryTrips: extrae el historial de la pila sin perder el contenido original
		vector<Trip> exportarHistoryTrips(TripManager& tripMgr)
		{
			vector<Trip> lista;
			::Stack<Trip>& history = tripMgr.getHistory();
			::Stack<Trip> temp;

			while (!history.isEmpty()) {
				Trip t = history.peek();
				lista.push_back(t);
				temp.push(t);
				history.pop();
			}
			while (!temp.isEmpty()) {
				history.push(temp.peek());
				temp.pop();
			}
			return lista;
		}

		vector<Trip> exportarTodosLosTrips(TripManager& tripMgr)
		{
			vector<Trip> total = exportarWaitingTrips(tripMgr);
			vector<Trip> activos = exportarActiveTrips(tripMgr);
			vector<Trip> historial = exportarHistoryTrips(tripMgr);
			total.insert(total.end(), activos.begin(), activos.end());
			total.insert(total.end(), historial.begin(), historial.end());
			return total;
		}

		void guardarDatos(FileManager& fileManager, AuthManager& authMgr, TripManager& tripMgr)
		{
			authMgr.saveAll();
			fileManager.guardarTripsTXT(exportarTodosLosTrips(tripMgr));
		}


		System::Void btnAccept_Click(System::Object^ sender, System::EventArgs^ e) {
			//limpia toda la pantalla de conductor encontrado
			this->lblFoundDriver->Visible = false;
			this->lblDriverName->Visible = false;
			this->lblDriverDni->Visible = false;
			this->btnAccept->Visible = false;
			this->btnDecline->Visible = false; \


			//Asigna variables para usarlas
			String^ dnii = dni;
			String^ o = origin;
			String^ d = destination;
			String^ dn = driverName;
			String^ dd = driverDni;

			//La misma logica que en la consola, buscar su ultimo viaje para completarlo y asi que solo halla uno en curso
			Trip activeT;
			while ((activeT = buscarViajeActivoDePasajero(*tripManager, msclr::interop::marshal_as<std::string>(dnii))).getTripId() != "") {
				tripManager->finishTrip(activeT.getTripId(), *authManager);
			}
			

			tripManager->createTrip(msclr::interop::marshal_as<std::string>(o), msclr::interop::marshal_as<std::string>(d), originalType, distance, msclr::interop::marshal_as<std::string>(dn), msclr::interop::marshal_as<std::string>(dd), msclr::interop::marshal_as<std::string>(dnii), fechaActual());

			
			if (!msclr::interop::marshal_as<std::string>(dd).empty()) {
				tripManager->assignDriver(msclr::interop::marshal_as<std::string>(dd), *authManager);
				guardarDatos(*fileManager, *authManager, *tripManager);
			}
			else {
				guardarDatos(*fileManager, *authManager, *tripManager);
			}
			Passenger p = authManager->getUserByDni(msclr::interop::marshal_as<std::string>(dnii));
			this->lblNumTrips->Text = gcnew String(std::to_string(p.getTotalTrips()).c_str());
			this->lblNumSpent->Text = String::Format("S/.{0:F2}", p.getTotalSpent());


			//Muestra el viaje en curso 
			this->lblOriginDestination->Text = o + " -> " + d;
			this->lblPriceNum->Text = L"S/." + calcPrice(originalType, distance);
			this->lblOriginDestination->Visible = true;
			switch (originalType) {
			case 1:
				this->lblTypeTripText->Text = "Economico";
				this->lblTypeTripText->ForeColor = System::Drawing::Color::LightGreen;
				break;
			case 2:
				this->lblTypeTripText->Text = "Standard";
				this->lblTypeTripText->ForeColor = System::Drawing::Color::LightSteelBlue;
				break;
			case 3:
				this->lblTypeTripText->Text = "Premium";
				this->lblTypeTripText->ForeColor = System::Drawing::Color::Goldenrod;
				break;
			}
			this->lblPrice->Visible = true;
			this->lblPriceNum->Visible = true;
			this->lblTypeTrip->Visible = true;
			this->lblTypeTripText->Visible = true;
			this->ActualTripTitle->Visible = true;

			String^ a = this->dni;

			// Vacia el contenedor de bloques del historial
			this->flowLayoutPnlHistorialDeViajes->Controls->Clear();

			// Se genera el vector de todos los viajes para conseguir los del usuario
			std::vector<Trip> historial = exportarHistoryTrips(*tripManager);

			// Filtramos e insertamos los viajes en el panel
			for (int i = 0; i < historial.size(); i++) {
				// Solo mostramos en el historial los viajes que le pertenecen al DNI del pasajero logueado
				if (historial[i].getPassengerDni() == msclr::interop::marshal_as<std::string>(a)) {
					AgregarBloqueHistorial(historial[i]);
				}
			}
		}


		System::Void btnDecline_Click(System::Object^ sender, System::EventArgs^ e) {
			//Limpia la pantalla de conductor encontrado
			this->lblFoundDriver->Visible = false;
			this->lblDriverName->Visible = false;
			this->lblDriverDni->Visible = false;
			this->btnAccept->Visible = false;
			this->btnDecline->Visible = false;

			Trip activeT;
			String^ a = this->dni;

			//Hace lo mismo que al cargar el formulario, busca el viaje que este en curso para mostrarlo en pantalla ya que fue cancelado el que se solicito
			if ((activeT = buscarViajeActivoDePasajero(*tripManager, msclr::interop::marshal_as<std::string>(a))).getTripId() != "") {
				String^ o = gcnew System::String(activeT.getOrigin().c_str());
				String^ d = gcnew System::String(activeT.getDestination().c_str());
				float price = activeT.getPrice();

				this->lblOriginDestination->Text = o + " -> " + d;
				this->lblPriceNum->Text = L"S/." + price;
				this->lblOriginDestination->Visible = true;
				switch (activeT.getTipe()) {
				case 1:
					this->lblTypeTripText->Text = "Economico";
					this->lblTypeTripText->ForeColor = System::Drawing::Color::LightGreen;

					break;
				case 2:
					this->lblTypeTripText->Text = "Standard";
					this->lblTypeTripText->ForeColor = System::Drawing::Color::LightSteelBlue;
					break;
				case 3:
					this->lblTypeTripText->Text = "Premium";
					this->lblTypeTripText->ForeColor = System::Drawing::Color::Goldenrod;
					break;
				}
				this->lblPrice->Visible = true;
				this->lblPriceNum->Visible = true;
				this->lblTypeTrip->Visible = true;
				this->lblTypeTripText->Visible = true;
				this->ActualTripTitle->Visible = true;

				this->lblNoTrip->Visible = false;
			}
			//Si no hay muestra que no hay viaje en curso
			else {
				this->lblNoTrip->Visible = true;
			}

		}


		void AgregarBloqueHistorial(const Trip& trip) {
			// 1. Determinar el ancho dinámico dependiendo si F11 está activo
			int anchoPanel = FormsStatus::isFullscreen ? 1863 : 1430;

			// 2. Crear el Panel Fila contenedor del item
			Panel^ itemPanel = gcnew Panel();
			itemPanel->BackColor = System::Drawing::Color::FromArgb(244, 246, 241);
			itemPanel->Size = System::Drawing::Size(anchoPanel, 72);
			itemPanel->Margin = System::Windows::Forms::Padding(0, 0, 0, 9);

			// 3. Crear el cuadrito decorativo a la izquierda
			Panel^ Cuadradito = gcnew Panel();
			Cuadradito->Location = System::Drawing::Point(14, 29);
			Cuadradito->Size = System::Drawing::Size(12, 12);

			switch (trip.getTipe()) {
			case 1: Cuadradito->BackColor = System::Drawing::Color::LightGreen; break;
			case 2: Cuadradito->BackColor = System::Drawing::Color::LightSteelBlue; break;
			case 3: Cuadradito->BackColor = System::Drawing::Color::Goldenrod; break;
			default: Cuadradito->BackColor = System::Drawing::Color::Black; break;
			}

			// 4. Crear el Texto de Ruta (Origen -> Destino)
			Label^ lblRuta = gcnew Label();
			lblRuta->Font = gcnew System::Drawing::Font(L"Bahnschrift", 14, System::Drawing::FontStyle::Bold);
			lblRuta->ForeColor = System::Drawing::Color::FromArgb(28, 31, 36);
			lblRuta->Location = System::Drawing::Point(32, 22);
			lblRuta->AutoSize = true;

			String^ origenCLI = gcnew String(trip.getOrigin().c_str());
			String^ destinoCLI = gcnew String(trip.getDestination().c_str());
			lblRuta->Text = origenCLI + L" -> " + destinoCLI;

			// 5. Crear el Texto del Precio
			Label^ lblPrecioItem = gcnew Label();
			lblPrecioItem->Font = gcnew System::Drawing::Font(L"Bahnschrift", 14, System::Drawing::FontStyle::Bold);
			lblPrecioItem->ForeColor = System::Drawing::Color::FromArgb(24, 27, 31);
			lblPrecioItem->Size = System::Drawing::Size(142, 25);

			// Anclaje a la derecha
			lblPrecioItem->Location = System::Drawing::Point(anchoPanel - 176, 22);
			lblPrecioItem->Anchor = static_cast<System::Windows::Forms::AnchorStyles>(System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Right);

			lblPrecioItem->TextAlign = System::Drawing::ContentAlignment::MiddleRight;
			lblPrecioItem->Text = System::String::Format(L"S/.{0:F2}", trip.getPrice());

			// 6. Armar la jerarquia de los controles
			itemPanel->Controls->Add(Cuadradito);
			itemPanel->Controls->Add(lblRuta);
			itemPanel->Controls->Add(lblPrecioItem);

			// 7. Meter el bloque final dentro del FlowLayoutPanel
			this->flowLayoutPnlHistorialDeViajes->Controls->Add(itemPanel);
		}

		// pictureBoxIcon: volver al menu principal
		System::Void pictureBoxIcon_Click(System::Object^ sender, System::EventArgs^ e)
		{

			if (FormsStatus::mainMenu != nullptr && !FormsStatus::mainMenu->IsDisposed)
			{
				FormsStatus::SaveWindow(this);
				FormsStatus::ApplyWindow(FormsStatus::mainMenu);
				FormsStatus::mainMenu->Show();
				FormsStatus::mainMenu->BringToFront();
				this->Hide();
			}

		}

	   //
	   // Actived Component: es un evento de Windows Forms que se dispara cada vez que el form se convierte en la ventana activa
	   //
	   System::Void PassengerMenuForm_Activated(System::Object^ sender, System::EventArgs^ e) {
		   
		   if (authManager != nullptr)
			   authManager->reloadPassengers();
		   LoadPassengerData();
		   
	   }
	   
	   System::Void PassengerMenuForm_Resize(System::Object^ sender, System::EventArgs^ e) {
	    
	   }





};
}
